#pragma once
#include "../InputContext.h"

class InputContextDiplomat
{
public:

	InputContextDiplomat
	(
		InputContext::NexusFieldProof proof_,
		std::unique_ptr<InputContext::ExecutionAgent>&& agent_,
		std::unique_ptr<InputContext::ToolLender>&& toolLender_
	);

	template<typename ToolType>
	auto& Access()
	{
		return *std::get<std::unique_ptr<ToolType>>(tools);
	}
	
private:

	std::tuple
	<
		std::unique_ptr<InputContext::ExecutionAgent>,
		std::unique_ptr<InputContext::ToolLender>
	>tools;
	
};

