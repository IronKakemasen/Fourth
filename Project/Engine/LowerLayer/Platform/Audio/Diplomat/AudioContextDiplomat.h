#pragma once
#include "../AudioContext.h"

class AudioContextDiplomat
{
public:

	AudioContextDiplomat
	(
		AudioContext::NexusFieldProof proof_,
		std::unique_ptr<AudioContext::ExecutionAgent>&& agent_
	);

	~AudioContextDiplomat();

	template<typename ToolType>
	auto& Access()
	{
		return *std::get<std::unique_ptr<ToolType>>(tools);
	}

private:

	std::tuple
	<
		std::unique_ptr<AudioContext::ExecutionAgent>
	>tools;

};

