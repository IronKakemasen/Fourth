#include "StaticRenderGraph.h"
#include "RenderGraphExecutor/CommonCmdExecutor/CommonCmdExecutor.h"
#include "RenderGraphExecutor/PathOperator/PathOperator.h"
#include "RenderGraphExecutor/FinalRenderer/FinalRenderer.h"
#include "Debugger/RenderGraphDebugger.h"


//外部
#include "../../../../LowerLayer/Dx12/Command/CommandContextDiplomats.h"



void RenderContext::StaticRenderGraph::Run
(
	NexusFieldProof proof_,
	AgentKey key_,
	UINT const frameIndex_,
	DescriptorHeapContextDiplomat& descriptorHeapContextDiplomat_,
	CommandContextDiplomat& commandContextDiplomat_,
	BufferContextDiplomat& bufferContextDiplomat_,
	SceneContextDiplomat& sceneContextDiplomat_,
	SwapChainContextDiplomat& swapChainContextDiplomat_,
	DebugContextDiplomat& debugContextDiplomat_,
	LightContextDiplomat& lightContextDiplomat_
)
{
	//runtimeCmdWrapperにアクセス
	auto& cToolLender = commandContextDiplomat_.Access<CommandContext::ToolLender>();
	CommandContext::ToolLender::LicenceType<RenderCmdWrapper> cLicence;
	auto& runtimeCmdWrapper = cToolLender.Lend<RenderCmdWrapper>(cLicence);

	//共通の描画コマンドをたたく
	commonCmdExecutor->ExecuteCommonCmds
	(
		frameIndex_,
		descriptorHeapContextDiplomat_,
		runtimeCmdWrapper,
		bufferContextDiplomat_,
		lightContextDiplomat_
	);

	//全Pathの更新処理
	pathOperator->Run
	(
		frameIndex_, 
		sceneContextDiplomat_,
		bufferContextDiplomat_,
		runtimeCmdWrapper
	);

#ifndef NDEBUG

	//デバッグ用に全てのレンダーターゲットのステートをReadに変える
	pathOperator->ChangeAllrenderTargetReading
	(
		bufferContextDiplomat_,
		runtimeCmdWrapper
	);

	//描画デバッグ
	debugger->Debug
	(
		*pathOperator,
		runtimeCmdWrapper,
		bufferContextDiplomat_,
		debugContextDiplomat_
	);

#endif // !NDEBUG

	//最終描画
	finalRenderer->RenderBackBuffer
	(
		frameIndex_, 
		runtimeCmdWrapper, 
		swapChainContextDiplomat_,
		bufferContextDiplomat_,
		debugContextDiplomat_,
		commandContextDiplomat_
	);


}

