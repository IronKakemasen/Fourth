#include "PreCompileHeader.h"
#include "AudioContextDiplomat.h"
#include "ExecutionAgent/AudioExecutionAgent.h"


AudioContextDiplomat::AudioContextDiplomat
(
	AudioContext::NexusFieldProof proof_,
	std::unique_ptr<AudioContext::ExecutionAgent>&& agent_
)
{
	std::get<std::unique_ptr<AudioContext::ExecutionAgent>>(tools) = std::move(agent_);

}

AudioContextDiplomat::~AudioContextDiplomat()
{

}
