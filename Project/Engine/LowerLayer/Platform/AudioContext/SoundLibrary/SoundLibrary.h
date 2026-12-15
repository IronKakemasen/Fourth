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

	template<SoundType type>
	std::unordered_map<std::string, SoundDataAI> const& WatchMap()const;

private:

	std::array<std::unordered_map<std::string, SoundDataAI> , (UINT)SoundType::kCount> soundMaps;

};

