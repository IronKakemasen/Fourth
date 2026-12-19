#include "PreCompileHeader.h"
#include "FrameContextDiplomat.h"
#include "ExecutionAgent/FrameExecutionAgent.h"



FrameContextDiplomat::FrameContextDiplomat
(
	FrameContext::NexusFieldProof proof_,
	std::unique_ptr<FrameContext::ExecutionAgent>&& agent_
)
{
	std::get<std::unique_ptr<FrameContext::ExecutionAgent>>(tools) = std::move(agent_);
}
