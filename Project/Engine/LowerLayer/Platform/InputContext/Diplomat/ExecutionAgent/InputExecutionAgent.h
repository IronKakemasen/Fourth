#pragma once
#include "../../InputContext.h"


class InputContext::ExecutionAgent
{
public:

	struct SceneContextProof;

	ExecutionAgent
	(
		NexusFieldProof proof_,
		InputInterface& inputInterface_,
		FrontlineSystemsDispatcher& frontlineSystemsDispatcher_
	);

	//InputInterfaceの更新処理を呼ぶ
	void RunInputInterface(NexusFieldProof proof_);

	//Inputの前線クラスをシーンに割り当てる
	FrontlineSystems* DispatchFrontlineSystems(SceneContextProof proof_);


private:

	InputInterface& inputInterface;
	FrontlineSystemsDispatcher& frontlineSystemsDispatcher;
};

