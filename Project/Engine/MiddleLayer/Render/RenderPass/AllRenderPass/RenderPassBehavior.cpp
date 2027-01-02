#include "PreCompileHeader.h"
#include "RenderPassBehavior.h"
#include "../PassDesc/PassDesc.h"
#include "../RuntimePassInfo/RuntimePassInfo.h"
#include "../../Runtime/PSO_PoolDispatcher/PSO_PoolDispatcher.h"


//外部
#include "../../../../LowerLayer/Buffer/Runtime/BufferDispatcher/BufferDispatcher.h"
#include "../../../../LowerLayer/Buffer/BufferDefinition/GPUBuffer/ColorBuffer/ColorBuffer.h"
#include "../../../../LowerLayer/Buffer/BufferDefinition/GPUBuffer/DepthStencilBuffer/DepthStencilBuffer.h"

#include "../../../../LowerLayer/Dx12/Command/Runtime/RenderCmdWrapper/RenderCmdWrapper.h"

#include "../../../../LowerLayer/Resource/Model/ModelStructure/Model.h"

#include "ImGuiInterface.h"


using namespace RenderStateComponent;
using namespace ShaderPathComponent;


RenderContext::PassBehavior::PassBehavior(NexusFieldProof proof_, std::unique_ptr<PassDesc>&& desc_)
	:desc(std::move(desc_))
{
	//ランタイムバリアキャッシュのキャパ確保
	barrierCache.reserve(kBarrierCacheCapacity);
}

///+///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///+///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///+///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void RenderContext::PassBehavior::CreatePassInfo
(
	NexusFieldProof proof_,
	std::vector<BufferUniqueID> const& refColorBuffersID_,
	std::vector<BufferUniqueID> const& refDepthStencilBuffersID_,
	UINT const refOffset_
) 
{
	runtimePassInfo.reset(new RuntimePassInfo(proof_, *desc, refColorBuffersID_, refDepthStencilBuffersID_,refOffset_));
}
///+///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///+///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///+///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void RenderContext::PassBehavior::DeletePassDesc(NexusFieldProof proof_)
{
	desc.reset();
}
///+///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///+///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///+///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
RenderContext::PassDesc& RenderContext::PassBehavior::RefPassDesc(NexusFieldProof proof)
{
	return *desc;
}
///+///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///+///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///+///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void RenderContext::PassBehavior::PitchBarrierCached(RenderCmdWrapper& cmdWrapper_)
{
	cmdWrapper_.ResourceBarrier((UINT)barrierCache.size(), barrierCache.data());
	barrierCache.clear();
}
///+///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///+///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///+///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void RenderContext::PassBehavior::BeginPass(RenderCmdWrapper& cmdWrapper_, BufferContext::BufferDispatcher& bufDispatcher_)
{
	auto const& colorBuffersInfo = runtimePassInfo->WatchColorBuffersInfo();
	UINT const numColorBuffers = UINT(colorBuffersInfo.size());
	auto const& depthStencilBufferInfo = runtimePassInfo->WatchDepthStencilBufferInfo();

	std::array<D3D12_CPU_DESCRIPTOR_HANDLE, D3D12_SIMULTANEOUS_RENDER_TARGET_COUNT> rtHandles;
	std::array<D3D12_RECT, D3D12_SIMULTANEOUS_RENDER_TARGET_COUNT> scissorRects;
	std::array<D3D12_VIEWPORT, D3D12_SIMULTANEOUS_RENDER_TARGET_COUNT> viewports;

	//まず描画先バッファのバリアを生成する
	std::pair<std::array<ColorBuffer*, D3D12_SIMULTANEOUS_RENDER_TARGET_COUNT>, DepthStencilBuffer*> renderTargets =
	TransitionDstWriteBuffersWriting
	(
		colorBuffersInfo,
		depthStencilBufferInfo,
		cmdWrapper_,
		bufDispatcher_
	);

	//参照バッファのバリアを生成する
	TransitionRefBuffersReading(cmdWrapper_, bufDispatcher_);

	//キャッシュされたバリアを張る
	PitchBarrierCached(cmdWrapper_);

	//カラーバッファ
	for (UINT i = 0;i < numColorBuffers;++i)
	{
		auto const& src = colorBuffersInfo[i];

		//パラメーターかき集め
		rtHandles[i] = PullHandleCPU<ColorBuffer>(renderTargets.first[i], bufDispatcher_);
		scissorRects[i] = src.scissorRect;
		viewports[i] = src.viewport;

		//ビュークリア。自前バッファのみ
		if(src.doClear) ClearColorBufferView(rtHandles[i], src.clearColor.data(), cmdWrapper_);
	}

	//行列のセット(深度のみのパスだとまずいかも)
	SetMatrix<D3D12_RECT>(numColorBuffers, scissorRects.data(), cmdWrapper_);
	SetMatrix<D3D12_VIEWPORT>(numColorBuffers, viewports.data(), cmdWrapper_);


	//深度ステンシルバッファ
	if (renderTargets.second)
	{
		//ハンドル取得
		D3D12_CPU_DESCRIPTOR_HANDLE dsvHandle = PullHandleCPU<DepthStencilBuffer>(renderTargets.second, bufDispatcher_);
		
		//ビュークリア。おなじく自前バッファのみ
		ClearDepthStencilBufferView(dsvHandle, cmdWrapper_);

		//描画先の設定
		SetRenderTargets(rtHandles, numColorBuffers, &dsvHandle, cmdWrapper_);
	}
	//無ければ
	else
	{
		//描画先の設定
		SetRenderTargets(rtHandles, numColorBuffers, nullptr, cmdWrapper_);
	}

	//このパスのルートコンスタンツを転送
	TransferRootConstants(cmdWrapper_);
}


std::pair<std::array<ColorBuffer*, D3D12_SIMULTANEOUS_RENDER_TARGET_COUNT>,DepthStencilBuffer*> RenderContext::PassBehavior::TransitionDstWriteBuffersWriting
(
	std::vector<RuntimePassInfo::ColorBuffer> const& colorBuffersInfo_,
	std::optional<RuntimePassInfo::DepthStencilBuffer> const& depthStencilBufferInfo_,
	RenderCmdWrapper& cmdWrapper_,
	BufferContext::BufferDispatcher& bufDispatcher_
)
{
	auto const numColorBuffers = colorBuffersInfo_.size();
	std::array<ColorBuffer*, D3D12_SIMULTANEOUS_RENDER_TARGET_COUNT> colorBuffers{};
	DepthStencilBuffer* depthStencilBuffer = nullptr;

	//描画先にステートを変化するためのバリアを張る
	for (size_t i = 0;i< numColorBuffers;++i)
	{
		//バッファ検索
		colorBuffers[i] = FindBufferWithID<ColorBuffer>(colorBuffersInfo_[i].bufferID, bufDispatcher_);

		//カラーバッファの状態をレンダーターゲットにするためにバリアを生成
		//Read -> Writeへ
		CreateBarrier<BufferUsage::kWrite>(colorBuffers[i]);
	}

	if (depthStencilBufferInfo_.has_value())
	{
		//バッファ検索
		depthStencilBuffer = FindBufferWithID<DepthStencilBuffer>(depthStencilBufferInfo_->bufferID, bufDispatcher_);

		//状態をレンダーターゲットにするためにバリアを生成
		//Read -> Writeへ
		CreateBarrier<BufferUsage::kWrite>(depthStencilBuffer);
	}

	//検索した描画先バッファを返す
	return std::make_pair(colorBuffers, depthStencilBuffer);
}
///+///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///+///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///+///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void RenderContext::PassBehavior::TransitionRefBuffersReading
(
	RenderCmdWrapper& cmdWrapper_,
	BufferContext::BufferDispatcher& bufDispatcher_
)
{
	//カラーバッファのと深度ステンシルバッファの参照先バッファID
	auto const& refBuffersIDColors = runtimePassInfo->WatchReferenceBufferIDs<RuntimePassInfo::ColorBuffer>();
	auto const& refBuffersIDDepths = runtimePassInfo->WatchReferenceBufferIDs<RuntimePassInfo::DepthStencilBuffer>();

	//すでに描画先の設定は終わっているので、全ての参照バッファのステートをReadへ遷移させる
	for (auto const& id : refBuffersIDColors)
	{
		//バッファ検索
		ColorBuffer* colorBuffer = FindBufferWithID<ColorBuffer>(id, bufDispatcher_);
		//Write -> Read  へ
		CreateBarrier<BufferUsage::kRead>(colorBuffer);
	}

	for (auto const& id : refBuffersIDDepths)
	{
		//バッファ検索
		DepthStencilBuffer* depthStencilBuffer = FindBufferWithID<DepthStencilBuffer>(id, bufDispatcher_);
		//Write -> Read  へ
		CreateBarrier<BufferUsage::kRead>(depthStencilBuffer);
	}
}
///+///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///+///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///+///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void RenderContext::PassBehavior::RenderOffScreen
(
	PSO_PoolDispatcher& psoDispatcher_, 
	RenderCmdWrapper& cmdWrapper_
)
{
	//psoDispatcherがキーをもとにpsoを検索
	GraphicsPSO_Key psoKey;
	psoKey.pass = runtimePassInfo->WatchPass();
	psoKey.fill = FillMode::kSolid;
	psoKey.cull = CullMode::kBack;
	psoKey.mesh = MeshType::kOffscreen;
	psoKey.material = Material::Type::kOffscreen;
	psoKey.blend = BlendMode::kDependsRenderPass;

	auto* srcPso = psoDispatcher_.AccessGraphicsPSO(psoKey);
	cmdWrapper_.SetPipelineState(srcPso);

	//どんなオフスクだろうが、フルスクリーントライアングルで頂点情報形成
	cmdWrapper_.DispatchMesh(3, 1, 1);
}
///+///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///+///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///+///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void RenderContext::PassBehavior::RenderModels
(
	std::unordered_map<uint64_t, std::pair<RenderStateKey, std::vector<Model*>>> const& modelContainer_,
	RenderStateComponent::FillMode const fillMode_,
	PSO_PoolDispatcher& psoDispatcher_,
	RenderCmdWrapper& cmdWrapper_
)
{
	//PSOキー
	GraphicsPSO_Key psoKey;
	psoKey.pass = runtimePassInfo->WatchPass();
	psoKey.fill = fillMode_;


	//このPassで描画対象の全モデルの走査
	for (auto const& [key, state_models] : modelContainer_)
	{
		psoKey.blend = runtimePassInfo->WatchBlendMode();

		//レンダーステートキーからPSOキーの一部を入力
		WritePsoKeyFromRenderStateKey(state_models.first, psoKey);
		
		//psoDispatcherがキーをもとにpsoを検索
		auto* srcPso = psoDispatcher_.AccessGraphicsPSO(psoKey);
		
		//psoをセット
		cmdWrapper_.SetPipelineState(srcPso);

		//modelConstantsのバインドスロット
		static auto const bindSlotModelConstants = ConstantBuffers::RootConstantsBindSlots::kModelConstants;
		static auto const bindSlotMaterialID = ConstantBuffers::RootConstantsBindSlots::kMaterialID;

		//おなじPSOごとに仕分けられているので、そこでも走査
		for (auto const& model : state_models.second)
		{
			//そのモデルを描画するかどうか
			if 
			(
				!model->DoesDraw
				(
					state_models.first.Get<RenderStateKey::Sequence::kBlendMode>(), 
					psoKey.material
				)
			) continue;

			//以下マルチメッシュ分も含めてドローコール
			auto const& meshletSize = model->WatchMeshletSize();

			for (size_t i = 0;i < meshletSize.size();++i)
			{
				//モデルのルートコンスタンツを転送
				cmdWrapper_.SetGraphicsRoot32BitConstants
				(
					(UINT)bindSlotModelConstants,
					ConstantBuffers::Num32BitValuesTable(bindSlotModelConstants),
					&model->WatchModelConstants()[i],
					0
				);

				//マテリアルIDをルートコンスタンツで転送
				cmdWrapper_.SetGraphicsRoot32BitConstants
				(
					(UINT)bindSlotMaterialID,
					ConstantBuffers::Num32BitValuesTable(bindSlotMaterialID),
					&model->WatchMaterials(i).WatchMaterialID(),
					0
				);

				//ドロー
				cmdWrapper_.DispatchMesh((UINT)meshletSize[i], 1, 1);
			}
		}
	}
}
///+///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///+///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///+///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void RenderContext::PassBehavior::TransferRootConstants(RenderCmdWrapper& cmdWrapper_)
{
	auto const bindSlot = ConstantBuffers::RootConstantsBindSlots::kPassConstants;

	cmdWrapper_.SetGraphicsRoot32BitConstants
	(
		(UINT)bindSlot,
		ConstantBuffers::Num32BitValuesTable(bindSlot),
		&runtimePassInfo->WatchRootConstants(),
		0
	);
}
///+///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///+///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///+///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void RenderContext::PassBehavior::SetRenderTargets
(
	std::array<D3D12_CPU_DESCRIPTOR_HANDLE, D3D12_SIMULTANEOUS_RENDER_TARGET_COUNT> const& rtHandles_,
	UINT const numRT_,
	D3D12_CPU_DESCRIPTOR_HANDLE* depthHandle_,
	RenderCmdWrapper& cmdWrapper_
)
{
	cmdWrapper_.OMSetRenderTargets(numRT_, rtHandles_.data(), false, depthHandle_);
}
///+///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///+///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///+///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
template<>
D3D12_CPU_DESCRIPTOR_HANDLE RenderContext::PassBehavior::PullHandleCPU
(
	ColorBuffer* buffer_,
	BufferContext::BufferDispatcher& bufDispatcher_
)
{
	auto* iColorBuffer = static_cast<IColorBuffer*>(buffer_);

	return iColorBuffer->OutProperRTVHeapHandle();
}
template<>
D3D12_CPU_DESCRIPTOR_HANDLE RenderContext::PassBehavior::PullHandleCPU
(
	DepthStencilBuffer* buffer_,
	BufferContext::BufferDispatcher& bufDispatcher_
)
{
	IDepthBuffer* iDepth = static_cast<IDepthBuffer*>(buffer_);

	return iDepth->OutProperDSVHeapHandle();
}
///+///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///+///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///+///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
template<>
ColorBuffer* RenderContext::PassBehavior::FindBufferWithID
(
	BufferUniqueID const id_,
	BufferContext::BufferDispatcher& bufDispatcher_
)
{
	//IDからカラーバッファを検索
	return static_cast<ColorBuffer*>(bufDispatcher_.Dispatch(id_));
}

template<>
DepthStencilBuffer* RenderContext::PassBehavior::FindBufferWithID
(
	BufferUniqueID const id_,
	BufferContext::BufferDispatcher& bufDispatcher_
)
{
	//IDから深度ステンシルバッファを検索
	return static_cast<DepthStencilBuffer*>(bufDispatcher_.Dispatch(id_));
}
///+///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///+///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///+///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void RenderContext::PassBehavior::ClearColorBufferView
(
	D3D12_CPU_DESCRIPTOR_HANDLE const handleCPU_,
	const FLOAT* clearColorPtr_,
	RenderCmdWrapper& cmdWrapper_
)
{
	cmdWrapper_.ClearRenderTargetView(handleCPU_, clearColorPtr_, 0, nullptr);
}
///+///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///+///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///+///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void RenderContext::PassBehavior::ClearDepthStencilBufferView
(
	D3D12_CPU_DESCRIPTOR_HANDLE const handleCPU_,
	RenderCmdWrapper& cmdWrapper_
)
{
	auto const& depthSInfo = runtimePassInfo->WatchDepthStencilBufferInfo();
	
	if (depthSInfo->doClear)
	{
		cmdWrapper_.ClearDepthStencilView
		(
			handleCPU_, 
			depthSInfo->doesClearStencil, 
			depthSInfo->clearDepth, 
			depthSInfo->clearStencil, 
			0,
			nullptr
		);
	}
}
///+///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///+///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///+///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
template<>
void RenderContext::PassBehavior::SetMatrix<D3D12_VIEWPORT>
(
	UINT const num_,
	const D3D12_VIEWPORT* matrix_,
	RenderCmdWrapper& cmdWrapper_
)
{
	cmdWrapper_.RSSetViewports(num_, matrix_);
}

template<>
void RenderContext::PassBehavior::SetMatrix<D3D12_RECT>
(
	UINT const num_,
	const D3D12_RECT* matrix_,
	RenderCmdWrapper& cmdWrapper_
)
{
	cmdWrapper_.RSSetScissorRects(num_, matrix_);
}
///+///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///+///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///+///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
template<BufferUsage usage>
void RenderContext::PassBehavior::CreateBarrier(IRenderTarget* buffer_)
{
	std::optional<D3D12_RESOURCE_BARRIER> barrierOpt = buffer_->CreateBarrier(usage);
	
	//リソースの遷移先が現在と同じだった場合、バリアを作る必要が無いため
	if(barrierOpt.has_value()) barrierCache.emplace_back(*barrierOpt);
}
///+///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///+///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///+///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
std::pair<std::optional<D3D12_GPU_DESCRIPTOR_HANDLE>,UINT> RenderContext::PassBehavior::Debug
(
	std::string const& passName_,
	BufferContext::BufferDispatcher& bufDispatcher_,
	RenderCmdWrapper& cmdWrapper_
)
{
	std::pair<std::optional<D3D12_GPU_DESCRIPTOR_HANDLE>, UINT> result;

#ifndef NDEBUG

	//バッファからSrvDescriptorHeapのGPUハンドルをもらって描画する

	ImGuiInterface::TextColored
	(
		ImGuiInterface::Color<ImGuiInterface::kGreen>(),
		("\"" + passName_ + "\"").c_str()
	);

	ImGuiInterface::BeginColumns(("##" + passName_).c_str(), 4,false);

	auto const& colorBuffersInfo = runtimePassInfo->WatchColorBuffersInfo();
	UINT cnt{};
	for (auto const& colorBuffer : colorBuffersInfo)
	{
		auto* buf = FindBufferWithID<ColorBuffer>(colorBuffer.bufferID, bufDispatcher_);

		D3D12_GPU_DESCRIPTOR_HANDLE gpuHandle = buf->OutProperSRVHandleGPU();

		std::string label = "ColorBuffer[" + std::to_string(cnt) + "]##" + passName_;
		
		if (ImGuiInterface::ImageButton(label.c_str(), gpuHandle, kDebugImageSizeX, kDebugImageSizeY))
		{
			result.first = gpuHandle;
			result.second = cnt;
		}

		cnt++;

		ImGuiInterface::NextColumn();
	}

	auto const& depthStencilBufferInfo = runtimePassInfo->WatchDepthStencilBufferInfo();
	if (depthStencilBufferInfo)
	{
		auto* buf = FindBufferWithID<DepthStencilBuffer>(depthStencilBufferInfo->bufferID, bufDispatcher_);
		
		D3D12_GPU_DESCRIPTOR_HANDLE gpuHandle = buf->OutProperSRVHandleGPU();

		std::string label = "DepthBuffer##" + passName_;

		if (ImGuiInterface::ImageButton(label.c_str(), gpuHandle, kDebugImageSizeX, kDebugImageSizeY))
		{
			result.first = gpuHandle;
			result.second = ++cnt;
		}

	}
	ImGuiInterface::EndColumns();
	
	ImGuiInterface::Separator();

#endif // !NDEBUG

	return result;
}

//所持しているバッファのステートをすべてReadへ変える
//IMGUiでテクスチャとして読み込むためのデバッグ用
void RenderContext::PassBehavior::ChangeOwnedBufferStateReading
(
	BufferContext::BufferDispatcher& bufDispatcher_,
	RenderCmdWrapper& cmdWrapper_
)
{
#ifndef NDEBUG

	auto const& colorBuffersInfo = runtimePassInfo->WatchColorBuffersInfo();
	for (auto const& colorBuffer : colorBuffersInfo)
	{
		auto* buf = FindBufferWithID<ColorBuffer>(colorBuffer.bufferID, bufDispatcher_);

		CreateBarrier<BufferUsage::kRead>(buf);
	}

	auto const& depthStencilBufferInfo = runtimePassInfo->WatchDepthStencilBufferInfo();
	if (depthStencilBufferInfo)
	{
		auto* buf = FindBufferWithID<DepthStencilBuffer>(depthStencilBufferInfo->bufferID, bufDispatcher_);
		CreateBarrier<BufferUsage::kRead>(buf);
	}

	//参照するバッファのステートを切り替えるバリアを張る
	PitchBarrierCached(cmdWrapper_);

#endif // !NDEBUG

}



template
void RenderContext::PassBehavior::CreateBarrier<BufferUsage::kRead>(IRenderTarget* buffer_);
template
void RenderContext::PassBehavior::CreateBarrier<BufferUsage::kWrite>(IRenderTarget* buffer_);
