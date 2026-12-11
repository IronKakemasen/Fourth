#pragma once
#include "../FrameContext.h"

#include "SimpleFreeList/SimpleFreeList.h"

class FrameContext::FrontlineSystemsDispatcher
{
public:

	FrontlineSystemsDispatcher(NexusFieldProof proof_, FrameController& frameController_);
	~FrontlineSystemsDispatcher();

	FrontlineSystems* Dispatch(AgentKey key_);

private:

	std::vector<std::unique_ptr<FrontlineSystems>> frontlineSystemsContainer;
	SimpleFreeList simpleFreeList;

};

