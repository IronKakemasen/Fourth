#pragma once
#include "../FrameContext.h"


class FrameContextDiplomat
{
public:

	FrameContextDiplomat
	(
		FrameContext::NexusFieldProof proof_,
		std::unique_ptr<FrameContext::ExecutionAgent>&& agent_
	);


	template<typename ToolType>
	auto& Access()
	{
		return *std::get<std::unique_ptr<ToolType>>(tools);
	}

private:

	std::tuple
	<
		std::unique_ptr<FrameContext::ExecutionAgent>
	>tools;

};

