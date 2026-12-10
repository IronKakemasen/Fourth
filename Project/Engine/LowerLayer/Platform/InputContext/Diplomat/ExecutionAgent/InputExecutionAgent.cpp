#include "PreCompileHeader.h"
#include "InputExecutionAgent.h"
#include "../../Runtime/InputInterface/InputInterface.h"
#include "../../InputFSDispatcher/InputFSDispatcher.h"
#include "InputAgentLicences.h"


InputContext::ExecutionAgent::ExecutionAgent
(
	NexusFieldProof proof_,
	InputInterface& inputInterface_,
	FrontlineSystemsDispatcher& frontlineSystemsDispatcher_
):inputInterface(inputInterface_), frontlineSystemsDispatcher(frontlineSystemsDispatcher_)
{

}

InputContext::FrontlineSystems*
InputContext::ExecutionAgent::DispatchFrontlineSystems(SceneContextProof proof_)
{
	return frontlineSystemsDispatcher.Dispatch(AgentKey{});
}

void InputContext::ExecutionAgent::RunInputInterface(NexusFieldProof proof_)
{
	inputInterface.Update(proof_, AgentKey{});
}
