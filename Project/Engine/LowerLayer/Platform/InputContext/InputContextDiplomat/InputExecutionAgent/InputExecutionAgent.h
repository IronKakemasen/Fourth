#pragma once
#include "../../InputContext.h"


class InputContext::ExecutionAgent
{
public:

	ExecutionAgent
	(
		NexusFieldProof proof_,
		InputInterface& inputInterface_
	);

	//InputInterfaceの更新処理を呼ぶ
	void RunInputInterface(NexusFieldProof proof_);


private:

	InputInterface& inputInterface;
};

