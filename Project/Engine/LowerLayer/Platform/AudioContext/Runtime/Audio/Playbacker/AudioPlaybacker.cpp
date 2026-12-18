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
        "音量調節でエラー",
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

void AudioContext::Audio::Playbacker::Replay(float startRate_)
{
    Stop();

    curPlayingRateRecorder = startRate_;
    
    //古いソースバッファを捨てる
    voice->FlushSourceBuffers();

    //Flushで古いバッファーの終了通知が処理されるのを待つ
    XAUDIO2_VOICE_STATE state{};
    do
    {
        voice->GetState(&state);
    } while (state.BuffersQueued != 0);

    //新しいソースバッファの作成
    CreateSourceBuffer(startRate_);

    Play();
}

void AudioContext::Audio::Playbacker::CreateSourceBuffer(float startRate_)
{
    XAUDIO2_BUFFER buffer{};
    UINT32 begin{};

    curPlayingRate = startRate_;

    if (startRate_ != 0.0f)
    {
        auto const* format = soundData.WatchFormat();

        if (format->nBlockAlign)
        {
            //サウンドのスタート秒数
            float startSec = soundData.GetDurationSeconds() * startRate_;

            UINT32 totalFrames = UINT32(soundData.pcm.size() / format->nBlockAlign);
            begin = UINT32(startSec * format->nSamplesPerSec);

            buffer.PlayLength = totalFrames - begin;
        }
    }

    buffer.Flags = XAUDIO2_END_OF_STREAM;
    buffer.AudioBytes = UINT32(soundData.pcm.size());
    buffer.pAudioData = soundData.pcm.data();
    buffer.LoopCount = isLoop ? XAUDIO2_LOOP_INFINITE : 0;
    buffer.PlayBegin = begin;


    XAUDIO2_VOICE_STATE state{};
    voice->GetState(&state);
    samplesPlayedOffset = state.SamplesPlayed;

    callback->ResetFlag();
    HRESULT hr = voice->SubmitSourceBuffer(&buffer);

    ErrorMessageOutput::Abort::DetectError
    (
        SUCCEEDED(hr),
        "ソースボイスのバッファ作成失敗",
        fileName
    );

}

void AudioContext::Audio::Playbacker::Debug()
{
    if (IsFinished())
    {
        if (ImGuiInterface::Button("RePlay"))
        {
            Replay(0.0f);
        }
    }
    else if (isStopped)
    {
        if (ImGuiInterface::Button("Play"))
        {
            Play();
        }
    }
    else if (!isStopped)
    {
        if (ImGuiInterface::Button("Stop"))
        {
            Stop();
        }
    }

    ImGuiInterface::SameLine();

    //再生場所変更
    ImGuiInterface::Slider("##curPlayingRate", curPlayingRate, 0.0f, 1.0f);

    //スライダー操作中かどうか
    bool isSliderActive = ImGuiInterface::IsItemActive();

    //毎フレームソースバッファを作るわけにはいかんので、ボタンを話した瞬間に限定する
    if (ImGuiInterface::IsItemDeactivatedAfterEdit())
    {
        Replay(curPlayingRate);
    }
    else if (!isSliderActive)
    {
        CalcPlayingRate();
    }

    if (ImGuiInterface::Slider("Volume", curVolume, 0.0f, 1.0f))
    {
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
}



float AudioContext::Audio::Playbacker::GetPlaybackSeconds() const
{
    XAUDIO2_VOICE_STATE state{};
    voice->GetState(&state);

    auto const* format = soundData.WatchFormat();

    if (format->nSamplesPerSec == 0) return 0.0f;

    UINT64 played = state.SamplesPlayed - samplesPlayedOffset;

    return float(played) / float(format->nSamplesPerSec);
}

void AudioContext::Audio::Playbacker::CalcPlayingRate()
{
    float duration = soundData.GetDurationSeconds();
    float PlaybackSeconds = GetPlaybackSeconds();

    if (duration != 0.0f)curPlayingRate = curPlayingRateRecorder + GetPlaybackSeconds() / duration;

    curPlayingRate = Comparison::Min(curPlayingRate, 1.0f);
}

