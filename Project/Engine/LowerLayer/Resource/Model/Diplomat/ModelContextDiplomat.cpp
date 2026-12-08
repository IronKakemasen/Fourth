#include "PreCompileHeader.h"
#include "ModelContextDiplomat.h"
#include "ExecutionAgent/ModelContextExecutionAgent.h"
#include "ToolLender/ModelContextToolLender.h"
#include "CmdProvider/ModelContextCmdProvider.h"

ModelContextDiplomat::ModelContextDiplomat
(
	ModelContext::NexusFieldProof proof_,
	std::unique_ptr<ModelContext::ExecutionAgent>&& agent_,
	std::unique_ptr<ModelContext::ToolLender>&& toolLender_,
	std::unique_ptr<ModelContext::CommandProvider>&& cmdProvider_

)
{
	std::get<std::unique_ptr<ModelContext::ExecutionAgent>>(tools) = std::move(agent_);
	std::get<std::unique_ptr<ModelContext::ToolLender>>(tools) = std::move(toolLender_);
	std::get<std::unique_ptr<ModelContext::CommandProvider>>(tools) = std::move(cmdProvider_);

}

