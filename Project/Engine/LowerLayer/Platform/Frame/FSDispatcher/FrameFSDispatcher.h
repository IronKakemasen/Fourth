#pragma once
#include "../FrameContext.h"

#include "SimpleFreeList/SimpleFreeList.h"

class FrameContext::FSDispatcher
{
public:

	FSDispatcher(NexusFieldProof proof_, FrameController& frameController_);
	~FSDispatcher();

	FrontlineSystems* Dispatch(AgentKey key_);

private:

	std::vector<std::unique_ptr<FrontlineSystems>> frontlineSystemsContainer;
	SimpleFreeList simpleFreeList;

};

