#include "PreCompileHeader.h"
#include "AudioCore.h"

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
