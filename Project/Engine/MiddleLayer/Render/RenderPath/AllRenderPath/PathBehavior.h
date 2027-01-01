#pragma once
#include "../../RenderContext.h"
#include "../../RenderPass/AllRenderPass/AllPassFwd.h"
#include "../../RenderPass/AllRenderPass/RenderPassTraits.h"
#include "../../../../LowerLayer/RenderStateComponent.h"
#include "../../RenderPass/AllRenderPass/RenderPassBehavior.h"



//外部
#include "../../../../LowerLayer/Buffer/BufferContext.h"

class Model;
struct RenderStateKey;
class RenderCmdWrapper;

class RenderContext::PathBehavior
{
public:

	PathBehavior(NexusFieldProof proof_,std::string const& name_);
	virtual ~PathBehavior() = default;

	//PathCreatorがジェーソンファイルから使用するPassを詰めてくれる
	template<typename PassType>
	void AddPass(NexusFieldProof proof_ , PassType* pass_)
	{
		std::get<PassType*>(passes) = pass_;
	}

	auto const& WatchName()const { return  name; }

	virtual void Run
	(
		std::vector<std::unordered_map<uint64_t, std::pair<RenderStateKey, std::vector<Model*>>>> const& modelContainer_,
		RenderStateComponent::FillMode const modelFillMode_,
		PSO_PoolDispatcher& psoDispatcher_,
		RenderCmdWrapper& cmdWrapper_,
		BufferContext::BufferDispatcher& bufDispatcher_
	) = 0;

	//Passのデバッグを回す
	//戻り値は、選択したバッファのgpuHandleとパスの名前
	std::pair<std::string, D3D12_GPU_DESCRIPTOR_HANDLE> RunPassDebug
	(
		BufferContext::BufferDispatcher& bufDispatcher_,
		RenderCmdWrapper& cmdWrapper_
	);

	//全てのパスの所有しているレンダーターゲット用のバッファのステートを変える
	//デバッグ用
	void ChangeAllrenderTargetReading
	(
		BufferContext::BufferDispatcher& bufDispatcher_,
		RenderCmdWrapper& cmdWrapper_
	);

protected:

	//Passの更新処理を呼ぶ
	template<typename PassType>
	void CallPassUpdate
	(
		std::vector<std::unordered_map<uint64_t, std::pair<RenderStateKey, std::vector<Model*>>>> const& modelContainer_,
		RenderStateComponent::FillMode const modelFillMode_,
		PSO_PoolDispatcher& psoDispatcher_,
		RenderCmdWrapper& cmdWrapper_,
		BufferContext::BufferDispatcher& bufDispatcher_
	)
	{
		auto* dstPass = std::get<PassType*>(passes);

		//描画先設定の詰め込みであるBeginPassを呼ぶ
		dstPass->BeginPass(cmdWrapper_, bufDispatcher_);

		//対象パスが描画を担当するモデルコンテナを指定
		auto const& srcModelContainer = modelContainer_.at((UINT)RenderPassTraits::PassClassTraits<PassType>::kPassEnum);

		dstPass->Update
		(
			srcModelContainer,
			modelFillMode_,
			psoDispatcher_,
			cmdWrapper_,
			bufDispatcher_
		);
	}


	//名前。pathシーケンス初期化のために所持する
	std::string name;

	//パフォーマンス稼ぎたいのでanyではなくtupleで
	AllPassPtr passes;
};

