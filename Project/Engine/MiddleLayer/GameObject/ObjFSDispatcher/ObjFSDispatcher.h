#pragma once
#include "../GameObjectContext.h"

//外部
#include "SimpleFreeList/SimpleFreeList.h"




class GameObjectContext::FrontlineSystemsDispatcher
{
public:

	FrontlineSystemsDispatcher
	(
		NexusFieldProof proof_, 
		GameObjectCreator& gameObjectCreator_,
		GameObjSetupper& gameObjSetupper_
	);

	~FrontlineSystemsDispatcher();


	FrontlineSystems* Dispatch(AgentKey key_);


private:

	std::vector<std::unique_ptr<FrontlineSystems>> frontlineSystems;
	SimpleFreeList simpleFreeList;
};

