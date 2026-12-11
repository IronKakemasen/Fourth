#pragma once
#include "../../FrameContext.h"

class FrameContext::ExecutionAgent
{
public:

	ExecutionAgent
	(
		NexusFieldProof proof_,
		FrameController& frameController_
	);


	//フレームレートの制限をする
	void ControlFrameRate(NexusFieldProof proof_);



private:

	FrameController& frameController;


};

