#include "PreCompileHeader.h"
#include "LightContextDiplomat.h"
#include "ExecutionAgent/LightContextExecutionAgent.h"

LightContextDiplomat::LightContextDiplomat
(
	LightContext::NexusFieldProof proof_,
	std::unique_ptr<LightContext::ExecutionAgent>&& executionAgent_
)
{
	std::get<std::unique_ptr<LightContext::ExecutionAgent>>(tools) = std::move(executionAgent_);
}

LightContextDiplomat::~LightContextDiplomat()
{

}
