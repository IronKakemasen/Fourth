#pragma once
#include "../../AudioContext.h"

class AudioContext::FrontlineSystems
{
public:

	FrontlineSystems(NexusFieldProof proof_, Audio& audio_);

	PlaybackId PlaySE(std::string const& soundName_, float volume_ = 0.5f);
	void PlaySE(PlaybackId id_);
	void StopSE(PlaybackId id_);
	void ChangeVolumeSE(PlaybackId id_, float volume_);

	void PlayBGM(std::string const& soundName_, bool isLoop_ = false, float volume_ = 0.5f);
	void PlayBGM();
	void StopBGM();
	void ChangeVolumeBGM(float volume_);

private:

	Audio& audio;
};

