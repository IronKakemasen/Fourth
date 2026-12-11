#pragma once
#include "../../GameObjectContext.h"

class GameObjectContext::ExecutionAgent
{
public:

	struct SceneContextProof;

	ExecutionAgent(NexusFieldProof proof_, FrontlineSystemsDispatcher& frontlineSystemsDispatcher_);

	//シーンにゲームオブジェクトの前線システムを渡す
	FrontlineSystems* DispatchFrontlineSystems(SceneContextProof proof_);

private:

	FrontlineSystemsDispatcher& frontlineSystemsDispatcher;
};

