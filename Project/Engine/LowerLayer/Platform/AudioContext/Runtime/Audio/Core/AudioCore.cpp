#include "PreCompileHeader.h"
#include "AudioCore.h"
#include "../Playbacker/AudioPlaybacker.h"
#include "../VoiceCallback/VoiceCallback.h"
#include "../../../../../../../External/AI/Audio/SoundData.h"


#pragma comment(lib,"xaudio2.lib")


namespace
{
    auto const fileName = "AudioCore.cpp";
}


AudioContext::Audio::Core::Core(NexusFieldProof proof_)
{
    Init();
}

AudioContext::Audio::Core::~Core()
{
    masteringVoice->DestroyVoice();
    xAudio2->Release();

    masteringVoice = nullptr;
    xAudio2 = nullptr;
}

std::unique_ptr<AudioContext::Audio::Playbacker> AudioContext::Audio::Core::CreatePlayback
(
    SoundDataAI const& soundData_,
    bool isLoop_
)
{
    IXAudio2SourceVoice* voice = nullptr;
    std::unique_ptr<VoiceCallback> voiceCallback = std::make_unique<VoiceCallback>();

    //ソースボイス作成
    HRESULT hr = xAudio2->CreateSourceVoice
    (
        &voice,
        soundData_.WatchFormat(),
        0,
        XAUDIO2_DEFAULT_FREQ_RATIO,
        voiceCallback.get()
    ); 

    ErrorMessageOutput::Abort::DetectError
    (
        SUCCEEDED(hr),
        "ソースボイスのバッファの作成失敗",
        fileName
    );

    return std::make_unique<Playbacker>
    (
        soundData_,
        voice,
        isLoop_,
        std::move(voiceCallback)
    );
}

void AudioContext::Audio::Core::Init()
{
    HRESULT hr = XAudio2Create
    (
        &xAudio2,
        0,
        XAUDIO2_DEFAULT_PROCESSOR
    );

    ErrorMessageOutput::Abort::DetectError
    (
        SUCCEEDED(hr),
        "xAudio2の作成に失敗",
        fileName
    );
    Logger::Log("Created XAudio2", fileName);


    hr = xAudio2->CreateMasteringVoice(&masteringVoice);

    if (FAILED(hr))
    {
        xAudio2->Release();

        ErrorMessageOutput::Abort::OutputError
        (
            "masteringVoiceの作成に失敗",
            fileName
        );
    }

    Logger::Log("Created masteringVoice", fileName);
}
