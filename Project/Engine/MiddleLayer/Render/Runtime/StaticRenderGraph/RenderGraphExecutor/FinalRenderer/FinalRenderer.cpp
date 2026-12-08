#include "PreCompileHeader.h"
#include "FinalRenderer.h"


//外部
#include "../../../../../../LowerLayer/Core/SwapChain/SwapChainContextDiplomats.h"
#include "../../../../../../LowerLayer/Core/SwapChain/SwapChainBuffer/SwapChainBuffer.h"
						
#include "../../../../../../LowerLayer/Core/Command/Runtime/RenderCmdWrapper/RenderCmdWrapper.h"
						
						 
#include "../../../../../../LowerLayer/Buffer/Runtime/BufferDispatcher/BufferDispatcher.h"
#include "../../../../../../LowerLayer/Buffer/BufferContextDiplomats.h"
#include "../../../../../../LowerLayer/Buffer/BufferDefinition/GPUBuffer/ColorBuffer/ColorBuffer.h"

#include "../../../../../../LowerLayer/DebugSystem/DebugContextDiplomats.h"



RenderContext::StaticRenderGraph::FinalRenderer::FinalRenderer
(
	NexusFieldProof proof_,
	ID3D12PipelineState* finalRenderingPso_,
	BufferUniqueID finalRefBufferID_
)
	:finalRenderingPso(finalRenderingPso_), finalRefBufferID(finalRefBufferID_)
{

}



void RenderContext::StaticRenderGraph::FinalRenderer::RenderBackBuffer
(
	UINT const frameIndex_,
	RenderCmdWrapper& renderCmdWrapper_,
	SwapChainContextDiplomat& swapChainContextDiplomat_,
	BufferContextDiplomat& bufferContextDiplomat_,
	DebugContextDiplomat& debugContextDiplomat_,
	CommandContextDiplomat& commandContextDiplomat_
)
{
	//BufferDispatcherにアクセス
	auto bToolLender = bufferContextDiplomat_.Access<BufferContext::ToolLender>();
	BufferContext::ToolLender::LicenceType<BufferContext::BufferDispatcher> bLicence;
	auto& bufferDispatcher = *bToolLender->Lend<BufferContext::BufferDispatcher>(bLicence);

	//参照する最終カラーバッファ
	auto* refColorBuffer = static_cast<ColorBuffer*>(bufferDispatcher.Dispatch(finalRefBufferID));

	//スワップチェーンバッファにアクセスする
	auto sToolLender = swapChainContextDiplomat_.Access<SwapChainContext::ToolLender>();
	SwapChainContext::ToolLender::LicenceType<SwapChainContext::SwapChainBuffer> sLicence;
	auto& swapChianBuffer = sToolLender.Lend<SwapChainContext::SwapChainBuffer>(sLicence);

	//スワップチェーンバッファの情報
	auto const& rtvHandle = swapChianBuffer.OutProperRtvHandle(frameIndex_);
	auto const& viewport_scissor = swapChianBuffer.WatchMatrices();

	//バックバッファが参照する最終カラーバッファ
	SRVHeapIndex refBufferSrvHeapIndex = refColorBuffer->OutProperSRVHeapIndex();
	auto const bindSlot = ConstantBuffers::RootConstantsBindSlots::kFinalColorBufferSrv;

	//参照する最終カラーバッファのsrvIndexをルートコンスタンツで送る
	renderCmdWrapper_.SetGraphicsRoot32BitConstants
	(
		(UINT)bindSlot,
		ConstantBuffers::Num32BitValuesTable(bindSlot),
		&refBufferSrvHeapIndex,
		0
	);

	//バリアキャッシュBegin
	std::vector<D3D12_RESOURCE_BARRIER> barrierCacheBegin;

	//参照先バッファのバリアを生成ー＞Read
	auto refColorBufferBarrierOpt = refColorBuffer->CreateBarrier(BufferUsage::kRead);
	if (refColorBufferBarrierOpt)barrierCacheBegin.emplace_back(*refColorBufferBarrierOpt);

	//バリアを張る→renderTarget
	barrierCacheBegin.emplace_back(swapChianBuffer.CreateBarrier<D3D12_RESOURCE_STATE_RENDER_TARGET>(frameIndex_));
	renderCmdWrapper_.ResourceBarrier((UINT)barrierCacheBegin.size(), barrierCacheBegin.data());

	//クリア
	renderCmdWrapper_.ClearRenderTargetView(rtvHandle, swapChianBuffer.WatchClearColor(), 0, nullptr);

	//描画先に設定
	renderCmdWrapper_.OMSetRenderTargets(1, &rtvHandle, false, nullptr);

	//DXの行列の設定
	renderCmdWrapper_.RSSetViewports(1, viewport_scissor.first);
	renderCmdWrapper_.RSSetScissorRects(1, viewport_scissor.second);

	//psoのセット
	renderCmdWrapper_.SetPipelineState(finalRenderingPso);



#ifndef NDEBUG

	//リリース以外では最終描画結果をImGuiウィンドウに描画
	DrawOnImGuiWindow
	(
		refColorBuffer,
		debugContextDiplomat_,
		commandContextDiplomat_
	);

#else

	//フルスクリーンで描画
	renderCmdWrapper_.DispatchMesh(3, 1, 1);

#endif // !NDEBUG


	//バリアを張る→Present
	auto barrier = swapChianBuffer.CreateBarrier<D3D12_RESOURCE_STATE_PRESENT>(frameIndex_);
	renderCmdWrapper_.ResourceBarrier(1, &barrier);
}

void RenderContext::StaticRenderGraph::FinalRenderer::DrawOnImGuiWindow
(
	ColorBuffer* refColorBuffer_,
	DebugContextDiplomat& debugContextDiplomat_,
	CommandContextDiplomat& commandContextDiplomat_
)
{
	//バックバッファをPRESENTにする前にImGuiの描画を差し込む
	D3D12_GPU_DESCRIPTOR_HANDLE gpuHadle = refColorBuffer_->OutProperSRVHandleGPU();

	auto& debugAgent = debugContextDiplomat_.Access<DebugContext::ExecutionAgent>();
	debugAgent.RenderImGui(DebugContext::ExecutionAgent::RenderContextProof{}, gpuHadle, commandContextDiplomat_);

}
