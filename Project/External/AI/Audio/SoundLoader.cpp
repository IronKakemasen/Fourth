#include "PreCompileHeader.h"
#include "SoundLoader.h"


#include <mfapi.h>
#include <mfidl.h>
#include <mfreadwrite.h>
#include <mferror.h>
#include "StringProcessing/StringProcessing.h"
#include "StringConverter/StringConverter.h"

#pragma comment(lib,"mfplat.lib")
#pragma comment(lib,"mfreadwrite.lib")
#pragma comment(lib,"mfuuid.lib")

namespace
{
	auto const fileName = "SoundFileLoaderAI.cpp";
	//MFStartupとMFShutdownを対で呼ぶ(内部で参照カウントされている)
	//Load内でMFのインターフェースより先に宣言し、最後に破棄されるようにする
	class MediaFoundationScope
	{
	public:
		MediaFoundationScope()
		{
			started = SUCCEEDED(MFStartup(MF_VERSION));
		}
		~MediaFoundationScope()
		{
			if (started) MFShutdown();
		}
		bool IsStarted()const { return started; }
	private:
		bool started = false;
	};
}

SoundDataAI SoundFileLoaderAI::Load(std::string const& filePath_)
{
	CheckExtension(filePath_);
	MediaFoundationScope mediaFoundationScope;
	ErrorMessageOutput::Assert::DetectError
	(
		mediaFoundationScope.IsStarted(),
		"MFStartup()に失敗",
		fileName
	);
	if (!mediaFoundationScope.IsStarted()) return SoundDataAI{};
	std::wstring filePathW = StringConverter::ConvertString(filePath_);
	HRESULT hr;
	//ファイルを開く(wav/mp3はここで中身が判別される)
	Microsoft::WRL::ComPtr<IMFSourceReader> reader;
	hr = MFCreateSourceReaderFromURL(filePathW.c_str(), nullptr, &reader);
	ErrorMessageOutput::Assert::DetectError
	(
		SUCCEEDED(hr),
		filePath_ + "このファイルの読み込みに失敗(ファイルが無い、または非対応の形式)",
		fileName
	);
	if (FAILED(hr)) return SoundDataAI{};
	//最初のオーディオストリームだけを読む
	reader->SetStreamSelection(MF_SOURCE_READER_ALL_STREAMS, FALSE);
	hr = reader->SetStreamSelection(MF_SOURCE_READER_FIRST_AUDIO_STREAM, TRUE);
	ErrorMessageOutput::Assert::DetectError
	(
		SUCCEEDED(hr),
		filePath_ + "にオーディオストリームが無い",
		fileName
	);
	if (FAILED(hr)) return SoundDataAI{};
	//デコード後の形式をPCMに指定(必要なデコーダーはリーダーが自動で挿入する)
	Microsoft::WRL::ComPtr<IMFMediaType> requestType;
	hr = MFCreateMediaType(&requestType);
	if (SUCCEEDED(hr)) hr = requestType->SetGUID(MF_MT_MAJOR_TYPE, MFMediaType_Audio);
	if (SUCCEEDED(hr)) hr = requestType->SetGUID(MF_MT_SUBTYPE, MFAudioFormat_PCM);
	if (SUCCEEDED(hr)) hr = reader->SetCurrentMediaType(MF_SOURCE_READER_FIRST_AUDIO_STREAM, nullptr, requestType.Get());
	ErrorMessageOutput::Assert::DetectError
	(
		SUCCEEDED(hr),
		filePath_ + "をPCMにデコードできない",
		fileName
	);
	if (FAILED(hr)) return SoundDataAI{};
	//実際にデコードされて出てくる形式を取得して保存
	Microsoft::WRL::ComPtr<IMFMediaType> outputType;
	hr = reader->GetCurrentMediaType(MF_SOURCE_READER_FIRST_AUDIO_STREAM, &outputType);
	WAVEFORMATEX* waveFormat = nullptr;
	UINT32 waveFormatSize = 0;
	if (SUCCEEDED(hr))
	{
		hr = MFCreateWaveFormatExFromMFMediaType(outputType.Get(), &waveFormat, &waveFormatSize, MFWaveFormatExConvertFlag_Normal);
	}
	ErrorMessageOutput::Assert::DetectError
	(
		SUCCEEDED(hr),
		filePath_ + "の出力形式(WAVEFORMATEX)の取得に失敗",
		fileName
	);
	if (FAILED(hr)) return SoundDataAI{};
	SoundDataAI soundDataAI{};
	soundDataAI.formatBytes.assign
	(
		reinterpret_cast<BYTE*>(waveFormat),
		reinterpret_cast<BYTE*>(waveFormat) + waveFormatSize
	);
	CoTaskMemFree(waveFormat);
	//再生時間からPCMのサイズを見積もり、先に確保しておく(取得できなければ確保しない)
	{
		PROPVARIANT duration;
		PropVariantInit(&duration);
		HRESULT durationHr = reader->GetPresentationAttribute(MF_SOURCE_READER_MEDIASOURCE, MF_PD_DURATION, &duration);
		if (SUCCEEDED(durationHr) && duration.vt == VT_UI8)
		{
			//durationは100ナノ秒単位
			double seconds = static_cast<double>(duration.uhVal.QuadPart) / 10000000.0;
			soundDataAI.pcm.reserve(static_cast<size_t>(seconds * soundDataAI.WatchFormat()->nAvgBytesPerSec));
		}
		PropVariantClear(&duration);
	}
	//ストリームの終端まで読み進めてPCMを連結していく
	while (true)
	{
		DWORD flags = 0;
		Microsoft::WRL::ComPtr<IMFSample> sample;
		hr = reader->ReadSample(MF_SOURCE_READER_FIRST_AUDIO_STREAM, 0, nullptr, &flags, nullptr, &sample);
		ErrorMessageOutput::Assert::DetectError
		(
			SUCCEEDED(hr) && !(flags & MF_SOURCE_READERF_ERROR),
			filePath_ + "のデコード中にエラー",
			fileName
		);
		if (FAILED(hr) || (flags & MF_SOURCE_READERF_ERROR)) return SoundDataAI{};
		if (sample)
		{
			Microsoft::WRL::ComPtr<IMFMediaBuffer> buffer;
			hr = sample->ConvertToContiguousBuffer(&buffer);
			BYTE* data = nullptr;
			DWORD length = 0;
			if (SUCCEEDED(hr)) hr = buffer->Lock(&data, nullptr, &length);
			ErrorMessageOutput::Assert::DetectError
			(
				SUCCEEDED(hr),
				filePath_ + "のサンプルバッファへのアクセスに失敗",
				fileName
			);
			if (FAILED(hr)) return SoundDataAI{};
			soundDataAI.pcm.insert(soundDataAI.pcm.end(), data, data + length);
			buffer->Unlock();
		}
		if (flags & MF_SOURCE_READERF_ENDOFSTREAM) break;
	}
	//ブロック(1サンプル×チャンネル数)の整数倍に切り詰めておく
	WORD blockAlign = soundDataAI.WatchFormat()->nBlockAlign;
	if (blockAlign > 0)
	{
		soundDataAI.pcm.resize(soundDataAI.pcm.size() - soundDataAI.pcm.size() % blockAlign);
	}
	ErrorMessageOutput::Assert::DetectError
	(
		!soundDataAI.pcm.empty(),
		filePath_ + "のPCMデータが空",
		fileName
	);
	if (soundDataAI.pcm.empty()) return SoundDataAI{};
	Logger::Log("Load SoundFile: " + filePath_, fileName);
	return soundDataAI;
}

void SoundFileLoaderAI::CheckExtension(std::string const& filePath_)
{
#ifdef _DEBUG

	if
		(
			!StringProcessing::CheckFileExtension(filePath_, ".wav") &&
			!StringProcessing::CheckFileExtension(filePath_, ".WAV") &&
			!StringProcessing::CheckFileExtension(filePath_, ".mp3") &&
			!StringProcessing::CheckFileExtension(filePath_, ".MP3")
			)
	{
		ErrorMessageOutput::Assert::OutputError(filePath_ + "のファイル指定子がwav,mp3以外", fileName);
	}

#endif // _DEBUG
}