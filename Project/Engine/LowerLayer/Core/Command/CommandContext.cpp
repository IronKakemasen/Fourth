#include "CommandContext.h"

//ツール
#include "Synchronizer/Synchronizer.h"
#include "Runtime/RenderCmdWrapper/RenderCmdWrapper.h"
#include "ResourceUploader/ResourceUploader.h"
#include "Runtime/CommandController/CommandController.h"
#include "CommandContextBuilder/CommandContextBuilder.h"

#include "Diplomat/CommandContextDiplomat.h"
#include "Diplomat/CmdProvider/CommandContextCmdProvider.h"
#include "Diplomat/ToolLender/CommandContextToolLender.h"
#include "Diplomat/ExecutionAgent/CommandContextExecutionAgent.h"

using namespace ProjectConfig::Render;

namespace
{
	auto fileName = "CommandContext.cpp";
}

CommandContext::~CommandContext() {}

CommandContext::CommandContext
(
	NexusFieldProof proof_,
	DeviceContextDiplomat& deviceContextDiplomat_
) 
{
	Logger::Entry("CommandContext: Constructor");

	//コアパーツの生成
	auto buildOutput = Builder::CreateCoreParts(proof_, deviceContextDiplomat_);
	fence = std::move(buildOutput.fence);
	fenceEvent = buildOutput.fenceEvent;
	commandList = std::move(buildOutput.commandList);
	commandAllocators = std::move(buildOutput.commandAllocators);
	commandQueue = std::move(buildOutput.commandQueue);


	synchronizer = std::make_unique<Synchronizer>(proof_,commandQueue.Get(), fence.Get(), &fenceCounters, &fenceEvent,&commonFenceValue);
	Logger::Log("Instantiate: Synchronizer", fileName);

	renderCmdWrapper = std::make_unique<RenderCmdWrapper>(proof_, commandList.Get());
	Logger::Log("Instantiate: RenderCmdWrapper", fileName);

	resourceUploader = std::make_unique<ResourceUploader>(proof_, deviceContextDiplomat_, commandQueue.Get(), *synchronizer);
	Logger::Log("Instantiate: ResourceUploader", fileName);

	//ランタイムでコマンドを利用するクラスの生成
	InstantiateRuntimeCommandControler(proof_);

	diplomat = std::make_unique<CommandContextDiplomat>
	(
		proof_,
		std::make_unique<CommandProvider>(proof_, *resourceUploader),
		std::make_unique<ToolLender>(proof_, *commandQueue.Get(),*commandList.Get(), *renderCmdWrapper),
		std::make_unique<ExecutionAgent>(proof_, *resourceUploader,*commandController)
	);

	Logger::Log("Instantiate: CommandContextDiplomat", fileName);

	Logger::End("CommandContext: Constructor");
}
///+///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///+///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///+///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void CommandContext::InstantiateRuntimeCommandControler(NexusFieldProof proof_)
{
	std::array<ID3D12CommandAllocator*, (UINT)NumBuffer::kDoubleBuffer> cmdAllocators;
	
	for (int i = 0;i < (UINT)NumBuffer::kDoubleBuffer;++i)
	{
		cmdAllocators.at(i) = commandAllocators.at(i).Get();
	}

	commandController = std::make_unique<CommandController>
	(
		proof_,
		commandQueue.Get(),
		cmdAllocators,
		commandList.Get(),
		*synchronizer
	);
	Logger::Log("Instantiate: CommandController", fileName);
}
///+///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///+///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///+///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void CommandContext::Finalize(NexusFieldProof proof_)
{
	synchronizer->WaitDirectly();
	CloseHandle(fenceEvent);
}



