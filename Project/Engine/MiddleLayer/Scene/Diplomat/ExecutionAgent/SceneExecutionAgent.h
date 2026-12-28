#pragma once
#include "../../Runtime/ScenePipeline/ScenePipeline.h"


class ModelContextDiplomat;
class CameraContextDiplomat;
class BufferContextDiplomat;

class SceneContext::ExecutionAgent
{

public:

	struct EngineInterfaceProof;
	struct RenderContextProof;

	ExecutionAgent(NexusFieldProof proof_, ScenePipeline& scenePipeline_);

	SceneBehavior::Output const& WatchCurSceneOutput(RenderContextProof proof_);

	void RunScenePipeline
	(
		NexusFieldProof proof_,
		DebugContextDiplomat& debugContextDiplomat_
	);

	void BatchSceneData
	(
		NexusFieldProof proof_,
		UINT const frameIndex_,
		ModelContextDiplomat& modelContextDiplomat_,
		CameraContextDiplomat& cameraContextDiplomat_,
		BufferContextDiplomat& bufferContextDiplomat_,
		MaterialContextDiplomat& materialContextDiplomat_,
		LightContextDiplomat& LightContextDiplomat_
	);


	template<typename SceneType>
	void CreateScene
	(
		EngineInterfaceProof const& proof_,
		std::string const& sceneName_,
		CameraContextDiplomat& cameraContextDiplomat_,
		ModelContextDiplomat& modelContextDiplomat_,
		GameObjectContextDiplomat& gameObjectContextDiplomat_,
		MaterialContextDiplomat& materialContextDiplomat_,
		InputContextDiplomat& inputContextDiplomat_,
		FrameContextDiplomat& frameContextDiplomat_,
		AudioContextDiplomat& audioContextDiplomat_,
		LightContextDiplomat& lightContextDiplomat_
	)
	{
		scenePipeline.CreateScene<SceneType>
		(
			AgentKey{},
			sceneName_,
			cameraContextDiplomat_,
			modelContextDiplomat_,
			gameObjectContextDiplomat_,
			materialContextDiplomat_,
			inputContextDiplomat_,
			frameContextDiplomat_,
			audioContextDiplomat_,
			lightContextDiplomat_
		);
	}

	void InitScenePipeline(NexusFieldProof proof_);


private:

	ScenePipeline& scenePipeline;
};

