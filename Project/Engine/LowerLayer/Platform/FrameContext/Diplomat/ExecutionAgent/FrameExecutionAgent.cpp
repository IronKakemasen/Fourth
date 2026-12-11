#include "PreCompileHeader.h"
#include "FrameExecutionAgent.h"
#include "../../Runtime/FrameController/FrameController.h"


FrameContext::ExecutionAgent::ExecutionAgent
(
	NexusFieldProof proof_,
	FrameController& frameController_
):frameController(frameController_)
{

}


void FrameContext::ExecutionAgent::ControlFrameRate(NexusFieldProof proof_)
{
	frameController.ControlFrameRate(proof_, AgentKey{});
}
