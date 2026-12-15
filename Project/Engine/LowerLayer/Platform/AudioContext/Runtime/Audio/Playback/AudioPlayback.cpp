#include "PreCompileHeader.h"
#include "AudioPlayback.h"
#include <xaudio2.h>
#include "../../../../../../../External/AI/Audio/SoundData.h"


AudioContext::Audio::Playback::Playback
(
    SoundDataAI const& soundData_,
    IXAudio2SourceVoice* voice_,
    std::unique_ptr<VoiceCallback>&& callback_
) :soundData(soundData_), voice(voice_), callback(std::move(callback_))
{

}


AudioContext::Audio::Playback::~Playback()
{
	if (voice) voice->DestroyVoice();
}

void AudioContext::Audio::Playback::Play()
{
    voice->Start();
}



