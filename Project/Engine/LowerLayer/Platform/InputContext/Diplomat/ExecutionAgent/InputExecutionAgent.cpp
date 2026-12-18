#include "PreCompileHeader.h"
#include "InputExecutionAgent.h"
#include "../../Runtime/InputInterface/InputInterface.h"
#include "../../FSDispatcher/InputFSDispatcher.h"
#include "InputAgentLicences.h"


InputContext::ExecutionAgent::ExecutionAgent
(
	NexusFieldProof proof_,
	InputInterface& inputInterface_,
	FSDispatcher& fsDispatcher_
):inputInterface(inputInterface_), fsDispatcher(fsDispatcher_)
{

}

InputContext::FrontlineSystems*
InputContext::ExecutionAgent::DispatchFrontlineSystems(SceneContextProof proof_)
{
	return fsDispatcher.Dispatch(AgentKey{});
}

void InputContext::ExecutionAgent::RunInputInterface(NexusFieldProof proof_)
{
	inputInterface.Update(proof_, AgentKey{});
}
