#pragma once
#include "../VoiceCallback/VoiceCallback.h"


struct SoundDataAI; 
struct IXAudio2SourceVoice;

class AudioContext::Audio::Playbacker
{
public:

    Playbacker
    (
        SoundDataAI const& soundData_,
        IXAudio2SourceVoice* voice_,
        bool isLoop_,
        std::unique_ptr<VoiceCallback>&& callback_
    );

    ~Playbacker();

    void Play();
    void Stop();
    void ChangeVolume(float volume_);


    bool IsFinished()const;
    bool IsStopped()const;
    bool IsLoop()const;

    void Debug();
private:

    //ソースボイスのバッファを作成
    void CreateSourceBuffer();

    IXAudio2SourceVoice* voice = nullptr;

    //巻き戻しなど、その音データの再参照が必要な時のために
    SoundDataAI const& soundData;

    bool isLoop = false;
    bool isStopped = false;
    float curVolume = 0.5f;

    std::unique_ptr<VoiceCallback> callback;
};

