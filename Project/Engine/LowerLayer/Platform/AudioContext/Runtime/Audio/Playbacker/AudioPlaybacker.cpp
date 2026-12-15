#include "PreCompileHeader.h"
#include "AudioPlaybacker.h"
#include "../VoiceCallback/VoiceCallback.h"
#include <xaudio2.h>
#include "../../../../../../../External/AI/Audio/SoundData.h"


//外部
#include "ImGuiInterface.h"

namespace
{
    auto const fileName = "AudioPlaybacker.cpp";
}

AudioContext::Audio::Playbacker::Playbacker
(
    SoundDataAI const& soundData_,
    IXAudio2SourceVoice* voice_,
    bool isLoop_,
    std::unique_ptr<VoiceCallback>&& callback_
) :soundData(soundData_), voice(voice_), isLoop(isLoop_), callback(std::move(callback_))
{
    CreateSourceBuffer();

}


AudioContext::Audio::Playbacker::~Playbacker()
{
	if (voice) voice->DestroyVoice();
}

void AudioContext::Audio::Playbacker::Play()
{
    HRESULT hr = voice->Start();
    isStopped = false;

#ifdef _DEBUG

    ErrorMessageOutput::Abort::DetectError
    (
        SUCCEEDED(hr),
        "音の再生でエラー",
        fileName
    );

#endif // _DEBUG

}

void AudioContext::Audio::Playbacker::Stop()
{
    HRESULT hr = voice->Stop();
    isStopped = true;

#ifdef _DEBUG

    ErrorMessageOutput::Abort::DetectError
    (
        SUCCEEDED(hr),
        "音の停止でエラー",
        fileName
    );

#endif // _DEBUG

}

void AudioContext::Audio::Playbacker::ChangeVolume(float volume_)
{
    curVolume = Comparison::Clamp(volume_, 0.0f, 1.0f);
    HRESULT hr = voice->SetVolume(curVolume, XAUDIO2_COMMIT_NOW);

#ifdef _DEBUG

    ErrorMessageOutput::Abort::DetectError
    (
        SUCCEEDED(hr),
        "音の音量調節でエラー",
        fileName
    );

#endif // _DEBUG

}


bool AudioContext::Audio::Playbacker::IsFinished()const
{
    return callback->IsFinished();
}

bool AudioContext::Audio::Playbacker::IsStopped()const
{
    return isStopped;
}

bool AudioContext::Audio::Playbacker::IsLoop()const
{
    return isLoop;
}

void AudioContext::Audio::Playbacker::CreateSourceBuffer()
{
    XAUDIO2_BUFFER buffer{};
    buffer.Flags = XAUDIO2_END_OF_STREAM;
    buffer.AudioBytes = UINT32(soundData.pcm.size());
    buffer.pAudioData = soundData.pcm.data();
    buffer.LoopCount = isLoop ? XAUDIO2_LOOP_INFINITE : 0;
    buffer.PlayBegin = 0;

    HRESULT hr = voice->SubmitSourceBuffer(&buffer);

    ErrorMessageOutput::Abort::DetectError
    (
        SUCCEEDED(hr),
        "ソースボイスのバッファ作成失敗",
        fileName
    );

    callback->ResetFlag();
}

void AudioContext::Audio::Playbacker::Debug()
{

    if (ImGuiInterface::Button("Play"))
    {
        if (IsFinished())CreateSourceBuffer();
        
        Play();
    }

    ImGuiInterface::SameLine();

    if (ImGuiInterface::Button("Stop"))
    {
        Stop();
    }

    ImGuiInterface::Slider("Volume", curVolume, 0.0f, 1.0f);

    HRESULT hr = voice->SetVolume(curVolume, XAUDIO2_COMMIT_NOW);

#ifdef _DEBUG

    ErrorMessageOutput::Abort::DetectError
    (
        SUCCEEDED(hr),
        "音の音量調節でエラー",
        fileName
    );

#endif

}



