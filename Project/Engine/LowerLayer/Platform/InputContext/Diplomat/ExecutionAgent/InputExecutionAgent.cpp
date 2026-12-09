#include "PreCompileHeader.h"
#include "InputExecutionAgent.h"
#include "../../Runtime/InputInterface/InputInterface.h"


InputContext::ExecutionAgent::ExecutionAgent
(
	NexusFieldProof proof_,
	InputInterface& inputInterface_,
	FrontlineSystemsDispatcher& frontlineSystemsDispatcher_
):inputInterface(inputInterface_), frontlineSystemsDispatcher(frontlineSystemsDispatcher_)
{

}



void InputContext::ExecutionAgent::RunInputInterface(NexusFieldProof proof_)
{
	inputInterface.Update(proof_, AgentKey{});
}
