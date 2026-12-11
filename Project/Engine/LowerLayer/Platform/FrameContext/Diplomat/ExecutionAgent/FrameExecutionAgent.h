#pragma once
#include "../../FrameContext.h"

class FrameContext::ExecutionAgent
{
public:

	struct SceneContextProof;

	ExecutionAgent
	(
		NexusFieldProof proof_,
		FrameController& frameController_,
		FrontlineSystemsDispatcher& frontlineSystemsDispatcher_
	);


	//フレームレートの制限をする
	void ControlFrameRate(NexusFieldProof proof_);
	//シーンに前線システムを割り当てる
	FrontlineSystems* DispatchFrontlineSystems(SceneContextProof proof_);


private:

	FrameController& frameController;
	FrontlineSystemsDispatcher& frontlineSystemsDispatcher;

};

