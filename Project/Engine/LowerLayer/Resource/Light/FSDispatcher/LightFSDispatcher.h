#pragma once
#include "../LightContext.h"

//外部
#include "SimpleFreeList/SimpleFreeList.h"

class LightContext::FSDispatcher
{

public:

	FSDispatcher(NexusFieldProof proof_, LightCreator& lightCreator_);
	~FSDispatcher();
	FrontlineSystems* Dispatch(AgentKey key_);

private:

	std::vector<std::unique_ptr<FrontlineSystems>> frontlineSystemsContainer;

	SimpleFreeList simpleFreeList;
};
