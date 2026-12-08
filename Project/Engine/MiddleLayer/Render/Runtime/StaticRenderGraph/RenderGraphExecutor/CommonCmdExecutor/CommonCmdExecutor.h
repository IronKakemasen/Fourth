#pragma once
#include "../../StaticRenderGraph.h"
#include "../../../../../../LowerLayer/Core/Command/CommandContext.h"

class RenderContext::StaticRenderGraph::CommonCmdExecutor
{
public:

	CommonCmdExecutor(NexusFieldProof proof_, ID3D12RootSignature* graphicsRootSig_);

	void ExecuteCommonCmds
	(
		UINT const frameIndex_,
		DescriptorHeapContextDiplomat& descriptorHeapContextDiplomat_,
		RenderCmdWrapper& runtimeWrapper_,
		BufferContextDiplomat& bufferContextDiplomat_
	);


	//以下ヘルパー
private:

	void SetGlobalConstantViews
	(
		UINT const frameIndex_, 
		RenderCmdWrapper& runtimeWrapper_,
		std::array<std::vector<D3D12_GPU_VIRTUAL_ADDRESS>, (UINT)ProjectConfig::Render::NumBuffer::kDoubleBuffer> const& constantsGPU_
	);

	void SetGraphicsRootSignature
	(
		RenderCmdWrapper& runtimeWrapper_
	);

	void SetDescriptorHeaps
	(
		ID3D12DescriptorHeap* descriptorHeap_,
		RenderCmdWrapper& runtimeWrapper_
	);


	ID3D12RootSignature* graphicsRootSig;
};

