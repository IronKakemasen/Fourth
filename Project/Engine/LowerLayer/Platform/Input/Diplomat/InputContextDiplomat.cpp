#include "PreCompileHeader.h"
#include "InputContextDiplomat.h"
#include "ExecutionAgent/InputExecutionAgent.h"
#include "ToolLender/InputContextToolLender.h"


InputContextDiplomat::InputContextDiplomat
(
	InputContext::NexusFieldProof proof_,
	std::unique_ptr<InputContext::ExecutionAgent>&& agent_,
	std::unique_ptr<InputContext::ToolLender>&& toolLender_
)
{
	std::get<std::unique_ptr<InputContext::ExecutionAgent>>(tools) = std::move(agent_);
	std::get<std::unique_ptr<InputContext::ToolLender>>(tools) = std::move(toolLender_);

}
