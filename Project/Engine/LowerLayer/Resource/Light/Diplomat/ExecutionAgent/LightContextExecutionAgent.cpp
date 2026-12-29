#include "PreCompileHeader.h"
#include "LightContextExecutionAgent.h"
#include "LightContextAgentLicences.h"
#include "../../FSDispatcher/LightFSDispatcher.h"
#include "../../Runtime/LightDataBatcher/LightDataBatcher.h"

LightContext::ExecutionAgent::ExecutionAgent
(
	NexusFieldProof proof_,
	FSDispatcher& fsDispatcher_,
	LightDataBatcher& lightDataBatcher_
):fsDispatcher(fsDispatcher_), lightDataBatcher(lightDataBatcher_)
{

}

LightContext::FrontlineSystems* LightContext::ExecutionAgent::DispatchFrontlineSystems(SceneContextProof proof_)
{
	return fsDispatcher.Dispatch(AgentKey{});
}

void LightContext::ExecutionAgent::BatchLightData
(
	SceneContextProof proof_,
	FrontlineSystems::LightContainer::ContainersConstRef const& containers_,
	UINT const frameIndex_,
	BufferContextDiplomat& bufferContextDiplomat_
)
{
	lightDataBatcher.Batch(AgentKey{}, containers_, frameIndex_, bufferContextDiplomat_);
}

std::array<UINT, (UINT)Light::Type::kCount> LightContext::ExecutionAgent::WatchNumLightsAreActivate
(
	RenderContextProof proof_
)const
{
	return lightDataBatcher.WatchNumLightsAreActivate(AgentKey{});
}
