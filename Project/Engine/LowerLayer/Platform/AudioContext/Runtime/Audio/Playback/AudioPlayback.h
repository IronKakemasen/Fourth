#pragma once
#include "../VoiceCallback/VoiceCallback.h"


struct SoundDataAI; 
struct IXAudio2SourceVoice;

class AudioContext::Audio::Playback
{
public:

    Playback
    (
        SoundDataAI const& soundData_,
        IXAudio2SourceVoice* voice_,
        std::unique_ptr<VoiceCallback>&& callback_
    );

    ~Playback();

    void Play();

private:

    IXAudio2SourceVoice* voice = nullptr;

    //巻き戻しなど、その音データの再参照が必要な時のために
    SoundDataAI const& soundData;

    bool loop = false;
    bool paused = false;

    std::unique_ptr<VoiceCallback> callback;
};

