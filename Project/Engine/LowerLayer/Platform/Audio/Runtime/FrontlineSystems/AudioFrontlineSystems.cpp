#include "PreCompileHeader.h"
#include "AudioFrontlineSystems.h"
#include "../Audio/Audio.h"


AudioContext::FrontlineSystems::FrontlineSystems(NexusFieldProof proof_, Audio& audio_)
	:audio(audio_)
{

}

PlaybackId AudioContext::FrontlineSystems::PlaySE(std::string const& soundName_, float volume_)
{
	return audio.PlaySE(soundName_, volume_);
}

void AudioContext::FrontlineSystems::PlaySE(PlaybackId id_)
{
	audio.PlaySE(id_);
}

void AudioContext::FrontlineSystems::StopSE(PlaybackId id_)
{
	audio.StopSE(id_);
}

void AudioContext::FrontlineSystems::ChangeVolumeSE(PlaybackId id_, float volume_)
{
	audio.ChangeVolumeSE(id_, volume_);
}

void AudioContext::FrontlineSystems::PlayBGM(std::string const& soundName_, bool isLoop_, float volume_)
{
	audio.PlayBGM(soundName_, isLoop_, volume_);
}

void AudioContext::FrontlineSystems::PlayBGM()
{
	audio.PlayBGM();
}

void AudioContext::FrontlineSystems::StopBGM()
{
	audio.StopBGM();
}

void AudioContext::FrontlineSystems::ChangeVolumeBGM(float volume_)
{
	audio.ChangeVolumeBGM(volume_);
}
