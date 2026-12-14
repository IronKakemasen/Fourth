#pragma once
#include "../../AudioContext.h"


class AudioContext::Audio
{
	struct Core;
	struct Playback;

public:

	Audio(NexusFieldProof proof_, SoundLibrary& soundLibrary_);
	~Audio();

private:

	SoundLibrary& soundLibrary;
	std::unique_ptr<Core> core;

	std::unordered_map<PlaybackId, std::unique_ptr<Playback>> playbacksSE;
	std::pair<PlaybackId, std::unique_ptr<Playback>> playbackBGM;
};


