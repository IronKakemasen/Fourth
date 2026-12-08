#pragma once
#include "../../CommandContext.h"


class CommandContext::CommandController
{
	//コマンドを実行する
	class CommandExecutor;

public:

	CommandController
	(
		NexusFieldProof proof_,
		ID3D12CommandQueue* commandQueue_,
		std::array<ID3D12CommandAllocator*, (UINT)ProjectConfig::Render::NumBuffer::kDoubleBuffer> commandAllocators_,
		ID3D12GraphicsCommandList6* commandList_,
		Synchronizer& synchronizer_
	);

	~CommandController();

	void RecordingStart(NexusFieldProof proof_, AgentKey key_, UINT frameIndex_);
	void ExecuteCommands(NexusFieldProof proof_, AgentKey key_, UINT frameIndex_);

private:
	std::unique_ptr<CommandExecutor> commandExecutor;
	Synchronizer& synchronizer;
};

