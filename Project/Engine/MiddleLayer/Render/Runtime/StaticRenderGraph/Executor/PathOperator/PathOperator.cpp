#include "PreCompileHeader.h"
#include "PathOperator.h"
#include "../../../../RenderPath/AllRenderPath/PathBehavior.h"


//外部
#include "../../../../../../LowerLayer/Dx12/Command/Runtime/RenderCmdWrapper/RenderCmdWrapper.h"
						 
#include "../../../../../../LowerLayer/Buffer/BufferContextDiplomats.h"
#include "../../../../../../LowerLayer/Buffer/Runtime/BufferDispatcher/BufferDispatcher.h"
#include "../../../../../../LowerLayer/Buffer/BufferDefinition/AllBuffersInclude.h"
						
#include "../../../../../Scene/Diplomat/SceneContextDiplomat.h"
#include "../../../../../Scene/Diplomat/ExecutionAgent/SceneExecutionAgent.h"
#include "../../../../../Scene/Diplomat/ExecutionAgent/SceneExecutionAgentLicences.h"
#include "../../../../../Scene/SceneStructure/SceneOutput/SceneOutput.h"

#include "../../../../../../LowerLayer/Resource/Model/ModelContextIncludes.h"



RenderContext::StaticRenderGraph::PathOperator::PathOperator
(
	NexusFieldProof proof_,
	std::vector<PathBehavior*> const& allPathPtr_,
	PSO_PoolDispatcher& pso_PoolDispatcher_,
	std::vector<BufferTraits::BufferTag> const& traceRefBuffersTag_,
	std::array<std::vector<BufferUniqueID> , BuildOutput::PassSetUpper::kNumRefBufferType> const& refBuffersArr_,
	BufferUniqueID const targetFillInRefBufferID_

):
	allPathPtr(allPathPtr_),
	pso_PoolDispatcher(pso_PoolDispatcher_), 
	traceRefBuffersTag(traceRefBuffersTag_), 
	targetFillInRefBufferID(targetFillInRefBufferID_),
	refBuffersArr(refBuffersArr_)
{
	//参照バッファの総和と同じになるはずなので、確保しておく
	refBufferSrvIndices.resize(traceRefBuffersTag.size());
}

void RenderContext::StaticRenderGraph::PathOperator::FillInRefBufferSrvIndices
(
	UINT const frameIndex_,
	BufferContextDiplomat& bufferContextDiplomat_
)
{
	//BufferDispatcherにアクセス
	auto& bToolLender = bufferContextDiplomat_.Access<BufferContext::ToolLender>();
	BufferContext::ToolLender::LicenceType<BufferContext::BufferDispatcher> bLicence;
	auto& bufferDispatcher = bToolLender.Lend<BufferContext::BufferDispatcher>(bLicence);

	//参照バッファの格納順は記録しているので、そこからバッファを検索→srvIndex格納
	std::array<UINT, BuildOutput::PassSetUpper::kNumRefBufferType> refBufferCnts{};

	for (size_t i = 0;i< traceRefBuffersTag.size();++i)
	{
		//参照バッファの種類
		UINT refTagIndex = (UINT)traceRefBuffersTag[i];
		BufferUniqueID refID = refBuffersArr[refTagIndex][refBufferCnts[refTagIndex]++];
		GPUBufferBehavior* refBuffer = bufferDispatcher.Dispatch(refID);

		//なるべくdynamic_castつかいたくないんで
		//参照先バッファのsrvHeapIndexを記録
		if (traceRefBuffersTag[i] == BufferTraits::BufferTag::kColor)
		{
			refBufferSrvIndices[i] = static_cast<ColorBuffer*>(refBuffer)->OutProperSRVHeapIndex();
		}
		else
		{
			refBufferSrvIndices[i] = static_cast<DepthStencilBuffer*>(refBuffer)->OutProperSRVHeapIndex();
		}		
	}

	//参照バッファ格納先のバッファを検索
	auto* targetFillInRefBuffer = static_cast<UploadStructuredBuffer*>(bufferDispatcher.Dispatch(targetFillInRefBufferID));
	//参照先バッファのsrvIndex群をframeIndex = 書き込み先インデックス指定
	//で書き込む
	targetFillInRefBuffer->WriteRange<SRVHeapIndex>(frameIndex_, refBufferSrvIndices);


}

void RenderContext::StaticRenderGraph::PathOperator::Run
(
	UINT const frameIndex_,
	SceneContextDiplomat& sceneContextDiplomat_,
	BufferContextDiplomat& bufferContextDiplomat_,
	RenderCmdWrapper& renderCmdWrapper_
)
{
	FillInRefBufferSrvIndices(frameIndex_, bufferContextDiplomat_);

	//BufferDispatcherにアクセス
	auto& bToolLender = bufferContextDiplomat_.Access<BufferContext::ToolLender>();
	BufferContext::ToolLender::LicenceType<BufferContext::BufferDispatcher> bLicence;
	auto& bufferDispatcher = bToolLender.Lend<BufferContext::BufferDispatcher>(bLicence);

	//現在稼働中のシーンから、モデルコンテナを渡してもらう
	auto& sAgent = sceneContextDiplomat_.Access<SceneContext::ExecutionAgent>();
	SceneContext::ExecutionAgent::RenderContextProof proof;
	auto const& sceneOutput = sAgent.WatchCurSceneOutput(proof);
	auto const* srcModelContainer = sceneOutput.WatchModelContainer();

	for (auto* path : allPathPtr)
	{
		path->Run
		(
			srcModelContainer->WatchSeparatedByRenderState(),
			modelFillMode, 
			pso_PoolDispatcher, 
			renderCmdWrapper_, 
			bufferDispatcher
		);
	}
}

std::pair<std::string, D3D12_GPU_DESCRIPTOR_HANDLE> RenderContext::StaticRenderGraph::PathOperator::RunPathDebug
(
	BufferContextDiplomat& bufferContextDiplomat_,
	RenderCmdWrapper& renderCmdWrapper_
)
{
	std::pair<std::string, D3D12_GPU_DESCRIPTOR_HANDLE> result;

	//BufferDispatcherにアクセス
	auto& bToolLender = bufferContextDiplomat_.Access<BufferContext::ToolLender>();
	BufferContext::ToolLender::LicenceType<BufferContext::BufferDispatcher> bLicence;
	auto& bufferDispatcher = bToolLender.Lend<BufferContext::BufferDispatcher>(bLicence);

	//全Pathのサムネイル登録とバリアは毎回必要なのでbreakせず最後まで回す
	for (auto* path : allPathPtr)
	{
		auto selected = path->RunPassDebug(bufferDispatcher, renderCmdWrapper_);

		//選択があったものだけ採用する。先に見つかった選択を優先
		if (result.first.empty() && !selected.first.empty())
		{
			result = std::move(selected);
		}
	}
	return result;	
}

void RenderContext::StaticRenderGraph::PathOperator::ChangeAllrenderTargetReading
(
	BufferContextDiplomat& bufferContextDiplomat_,
	RenderCmdWrapper& renderCmdWrapper_
)
{
	//BufferDispatcherにアクセス
	auto& bToolLender = bufferContextDiplomat_.Access<BufferContext::ToolLender>();
	BufferContext::ToolLender::LicenceType<BufferContext::BufferDispatcher> bLicence;
	auto& bufferDispatcher = bToolLender.Lend<BufferContext::BufferDispatcher>(bLicence);

	for (auto* path : allPathPtr)
	{
		path->ChangeAllrenderTargetReading(bufferDispatcher, renderCmdWrapper_);
	}
}


void RenderContext::StaticRenderGraph::PathOperator::ChangeDebugFillMode(RenderStateComponent::FillMode mode_)
{
	modelFillMode = mode_;
}
