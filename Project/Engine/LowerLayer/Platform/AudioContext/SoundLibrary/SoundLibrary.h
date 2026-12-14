#pragma once
#include "../AudioContext.h"
#include "../../../../../External/AI/Audio/SoundData.h"



struct SoundDataAI;

class AudioContext::SoundLibrary
{
public:

	SoundLibrary(NexusFieldProof proof_);

	void Import(std::string const& name_, SoundDataAI data_);
	//void Export(std::string const& name_);

private:

	std::unordered_map<std::string, SoundDataAI> soundMap;

};

