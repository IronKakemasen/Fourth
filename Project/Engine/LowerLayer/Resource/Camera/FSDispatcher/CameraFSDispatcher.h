#pragma once
#include "../CameraContext.h"
#include "SimpleFreeList/SimpleFreeList.h"

class CameraContext::FSDispatcher
{
public:

	FSDispatcher(NexusFieldProof proof_ ,CameraCreator& cameraCreator_);
	~FSDispatcher();

	FrontlineSystems* Dispatch(AgentKey key_);

private:

	std::vector<std::unique_ptr<FrontlineSystems>> frontlineSystemsContainer;
	SimpleFreeList simpleFreeList;
};

