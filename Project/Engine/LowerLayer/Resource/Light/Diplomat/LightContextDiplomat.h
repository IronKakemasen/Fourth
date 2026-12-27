#pragma once
#include "../LightContext.h"

class LightContextDiplomat
{

public:
	
	LightContextDiplomat
	(
		LightContext::NexusFieldProof proof_,
		std::unique_ptr<LightContext::ExecutionAgent>&& executionAgent_
	);
	
	~LightContextDiplomat();
	
	template<typename ToolType>
	auto& Access()
	{
		return *std::get<std::unique_ptr<ToolType>>(tools);
	}

private:

	std::tuple<std::unique_ptr<LightContext::ExecutionAgent>> tools;
};
