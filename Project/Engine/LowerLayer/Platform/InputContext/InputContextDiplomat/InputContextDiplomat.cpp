#include "PreCompileHeader.h"
#include "InputContextDiplomat.h"
#include "InputExecutionAgent/InputExecutionAgent.h"



InputContextDiplomat::InputContextDiplomat
(
	InputContext::NexusFieldProof proof_,
	std::unique_ptr<InputContext::ExecutionAgent>&& agent_
)
{
	std::get<std::unique_ptr<InputContext::ExecutionAgent>>(tools) = std::move(agent_);
}
