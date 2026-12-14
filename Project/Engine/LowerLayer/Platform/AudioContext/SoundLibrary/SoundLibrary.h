#pragma once
#include "../AudioContext.h"
#include "../SoundType.h"
#include "../../../../../External/AI/Audio/SoundData.h"


class AudioContext::SoundLibrary
{
public:

	SoundLibrary(NexusFieldProof proof_);

	template<SoundType type>
	void Import(std::string const& name_, SoundDataAI data_);

	template<SoundType type>
	SoundDataAI const& Export(std::string const& name_)const;

	void Log()const;

private:

	static constexpr UINT kNumSoundTypes = 2;
	std::array<std::unordered_map<std::string, SoundDataAI> , kNumSoundTypes> soundMaps;

};

