#pragma once
#include "../../StaticRenderGraph.h"

//外部
#include "../../../../../../LowerLayer/Dx12/Command/CommandContext.h"

class RenderContext::StaticRenderGraph::CommonCmdExecutor
{
public:

	CommonCmdExecutor(NexusFieldProof proof_, ID3D12RootSignature* graphicsRootSig_);

	void ExecuteCommonCmds
	(
		UINT const frameIndex_,
		DescriptorHeapContextDiplomat& descriptorHeapContextDiplomat_,
		RenderCmdWrapper& renderCmdWrapper_,
		BufferContextDiplomat& bufferContextDiplomat_,
		LightContextDiplomat& lightContextDiplomat_
	);


private:

	void SetGlobalConstantViews
	(
		UINT const frameIndex_, 
		RenderCmdWrapper& renderCmdWrapper_,
		std::array<std::vector<D3D12_GPU_VIRTUAL_ADDRESS>, (UINT)ProjectConfig::Render::NumBuffer::kDoubleBuffer> const& constantsGPU_
	);

	void SetGraphicsRootSignature(RenderCmdWrapper& renderCmdWrapper_);

	void SetDescriptorHeaps
	(
		ID3D12DescriptorHeap* descriptorHeap_,
		RenderCmdWrapper& renderCmdWrapper_
	);

	template<typename Diplomat>
	void SetRootConstants
	(
		RenderCmdWrapper& renderCmdWrapper_,
		Diplomat& diplomat_
	);

	ID3D12RootSignature* graphicsRootSig;
};

template<>
void RenderContext::StaticRenderGraph::CommonCmdExecutor::SetRootConstants
(
	RenderCmdWrapper& renderCmdWrapper_,
	LightContextDiplomat& diplomat_
);
