#pragma once
#include "../Audio.h"
#include <xaudio2.h>


struct SoundDataAI; 

struct AudioContext::Audio::Playback
{
    IXAudio2SourceVoice* voice = nullptr;

    //巻き戻しなど、その音データの再参照が必要な時のために
    SoundDataAI const* sound = nullptr;

    bool loop = false;
    bool paused = false;

};

