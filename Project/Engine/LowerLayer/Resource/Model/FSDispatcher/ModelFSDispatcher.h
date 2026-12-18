#pragma once
#include "../ModelContext.h"


//外部
#include "SimpleFreeList/SimpleFreeList.h"


class ModelContext::FSDispatcher
{
public:

	FSDispatcher(NexusFieldProof proof_, ModelCreator& modelCreator_);
	~FSDispatcher();


	FrontlineSystems* Dispatch(AgentKey key_);


private:

	std::vector<std::unique_ptr<FrontlineSystems>> frontlineSystems;
	SimpleFreeList simpleFreeList;
};

