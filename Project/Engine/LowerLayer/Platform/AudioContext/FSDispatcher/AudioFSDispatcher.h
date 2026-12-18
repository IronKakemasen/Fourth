#pragma once
#include "../AudioContext.h"
#include "SimpleFreeList/SimpleFreeList.h"


class AudioContext::FSDispatcher
{
public:

	FSDispatcher(NexusFieldProof proof_, Audio& audio_);
	~FSDispatcher();

	FrontlineSystems* Dispatch(AgentKey key_);

private:

	std::vector<std::unique_ptr<FrontlineSystems>> frontlineSystemsContainer;
	SimpleFreeList simpleFreeList;
};

