#pragma once
#include "../../AudioContext.h"
#include "../../SoundType.h"

class AudioContext::Audio
{
	class Core;
	class Playback;
	class VoiceCallback;

public:


	Audio(NexusFieldProof proof_, SoundLibrary& soundLibrary_);
	~Audio();

	template<SoundType type>
	PlaybackId Play(std::string const& soundName_);
	void Play(PlaybackId id_);


private:

	SoundLibrary& soundLibrary;
	std::unique_ptr<Core> core;


	PlaybackId seCnt{};
	std::unordered_map<PlaybackId, std::unique_ptr<Playback>> playbacksSE;
	std::pair<PlaybackId, std::unique_ptr<Playback>> playbackBGM;
};


template<>
PlaybackId AudioContext::Audio::Play<SoundType::kSE>(std::string const& soundName_);
template<>
PlaybackId AudioContext::Audio::Play<SoundType::kBGM>(std::string const& soundName_);
