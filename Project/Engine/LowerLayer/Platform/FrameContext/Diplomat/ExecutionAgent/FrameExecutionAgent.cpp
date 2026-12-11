#include "PreCompileHeader.h"
#include "FrameExecutionAgent.h"
#include "FrameExecutionAgentLicences.h"
#include "../../Runtime/FrameController/FrameController.h"
#include "../../FSDispatcher/FrameFSDispatcher.h"


FrameContext::ExecutionAgent::ExecutionAgent
(
	NexusFieldProof proof_,
	FrameController& frameController_,
	FrontlineSystemsDispatcher& frontlineSystemsDispatcher_
):frameController(frameController_), frontlineSystemsDispatcher(frontlineSystemsDispatcher_)
{

}


void FrameContext::ExecutionAgent::ControlFrameRate(NexusFieldProof proof_)
{
	frameController.ControlFrameRate(proof_, AgentKey{});
}

FrameContext::FrontlineSystems* FrameContext::ExecutionAgent::DispatchFrontlineSystems(SceneContextProof proof_)
{
	return frontlineSystemsDispatcher.Dispatch(AgentKey{});
}
