#pragma once
#include "../InputContext.h"

#include "SimpleFreeList/SimpleFreeList.h"


class InputContext::FrontlineSystemsDispatcher
{

public:

	FrontlineSystemsDispatcher(NexusFieldProof proof_, InputInterface& inputInterface_);
	~FrontlineSystemsDispatcher();

	FrontlineSystems* Dispatch(AgentKey key_);

private:

	std::vector<std::unique_ptr<FrontlineSystems>> inputFrontlineSystemsContainer;
	SimpleFreeList simpleFreeList;

};

