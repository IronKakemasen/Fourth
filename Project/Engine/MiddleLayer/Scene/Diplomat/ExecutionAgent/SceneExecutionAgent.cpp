#include "PreCompileHeader.h"
#include "SceneExecutionAgent.h"
#include "SceneExecutionAgentLicences.h"

SceneContext::ExecutionAgent::ExecutionAgent(NexusFieldProof proof_, ScenePipeline& scenePipeline_)
	:scenePipeline(scenePipeline_)
{

}

SceneBehavior::Output const& SceneContext::ExecutionAgent::WatchCurSceneOutput(RenderContextProof proof_)
{
	return scenePipeline.WatchCurSceneOutput(AgentKey{});
}

void SceneContext::ExecutionAgent::RunScenePipeline
(
	NexusFieldProof proof_,
	DebugContextDiplomat& debugContextDiplomat_
)
{
	scenePipeline.Update(proof_, AgentKey{}, debugContextDiplomat_);
}

void SceneContext::ExecutionAgent::BatchSceneData
(
	NexusFieldProof proof_,
	UINT const frameIndex_,
	ModelContextDiplomat& modelContextDiplomat_,
	CameraContextDiplomat& cameraContextDiplomat_,
	BufferContextDiplomat& bufferContextDiplomat_,
	MaterialContextDiplomat& materialContextDiplomat_,
	LightContextDiplomat& LightContextDiplomat_
)
{
	scenePipeline.BatchSceneData
	(
		proof_,
		AgentKey{},
		frameIndex_,
		modelContextDiplomat_,
		cameraContextDiplomat_,
		bufferContextDiplomat_,
		materialContextDiplomat_,
		LightContextDiplomat_
	);
}

void SceneContext::ExecutionAgent::InitScenePipeline(NexusFieldProof proof_)
{
	scenePipeline.Init(proof_, AgentKey{});
}

