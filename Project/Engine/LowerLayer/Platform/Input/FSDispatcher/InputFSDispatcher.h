#pragma once
#include "../InputContext.h"

#include "SimpleFreeList/SimpleFreeList.h"


class InputContext::FSDispatcher
{

public:

	FSDispatcher(NexusFieldProof proof_, InputInterface& inputInterface_);
	~FSDispatcher();

	FrontlineSystems* Dispatch(AgentKey key_);

private:

	std::vector<std::unique_ptr<FrontlineSystems>> inputFrontlineSystemsContainer;
	SimpleFreeList simpleFreeList;

};

