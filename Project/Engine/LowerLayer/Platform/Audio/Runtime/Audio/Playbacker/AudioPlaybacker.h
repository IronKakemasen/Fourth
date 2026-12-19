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

    //再再生する
    void Replay(float startRate_);
    //ソースボイスのバッファを作成
    void CreateSourceBuffer(float startRate_ = 0.0f);
    //何秒間再生されたか
    float GetPlaybackSeconds() const;
    //再生時間のポジションを計算する
    void CalcPlayingRate();

    IXAudio2SourceVoice* voice = nullptr;

    //巻き戻しなど、その音データの再参照が必要な時のために
    SoundDataAI const& soundData;

    bool isLoop = false;
    bool isStopped = true;
    float curVolume = 0.5f;
    //現在流している割合
    float curPlayingRate{};
    //スライドで弄ったcurPlayingRateの記録用
    float curPlayingRateRecorder{};

    UINT64 samplesPlayedOffset{};

    std::unique_ptr<VoiceCallback> callback;
};

