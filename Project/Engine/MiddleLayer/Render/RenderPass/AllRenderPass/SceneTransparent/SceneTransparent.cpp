#include "PreCompileHeader.h"
#include "SceneTransparent.h"


#include "../../PassDesc/PassDesc.h"

SceneTransparent::SceneTransparent(RenderContext::NexusFieldProof proof_, std::unique_ptr<RenderContext::PassDesc>&& desc_)
	:RenderContext::PassBehavior(proof_, std::move(desc_))
{

}

void SceneTransparent::Update
(
	[[maybe_unused]] std::unordered_map<uint64_t, std::pair<RenderStateKey, std::vector<Model*>>> const& modelContainer_,
	[[maybe_unused]] RenderStateComponent::FillMode const modelFillMode_,
	RenderContext::PSO_PoolDispatcher& psoDispatcher_,
	RenderCmdWrapper& cmdWrapper_,
	[[maybe_unused]] BufferContext::BufferDispatcher& bufDispatcher_
)
{
	//モデルの描画はもちろんします。
	//RenderModels(modelContainer_, modelFillMode_, psoDispatcher_, cmdWrapper_);

}
