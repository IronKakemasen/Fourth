#include "PreCompileHeader.h"
#include "SceneDataBatchingPlace.h"
#include "../../../SceneStructure/SceneOutput/SceneOutput.h"

//外部
#include "../../../../../LowerLayer/Resource/Camera/CameraContextDiplomats.h"

#include "../../../../../LowerLayer/Resource/Model/ModelContextDiplomatIncludes.h"
#include "../../../../../LowerLayer/Resource/Model/Runtime/FrontlineSystems/ModelContainer/ModelContainer.h"

#include "../../../../../LowerLayer/Resource/Material/MaterialContextDiplomats.h"

#include "../../../../../LowerLayer/Resource/Light/LightContextDiplomats.h"
#include "../../../../../LowerLayer/Resource/Light/Runtime/FrontlineSystems/LightContainer/LightContainer.h"

using namespace ProjectConfig::Render;

void SceneContext::ScenePipeline::SceneDataBatchingPlace::BatchingPlace
(
	UINT const frameIndex_,
	SceneBehavior::Output const& sceneOutput_,
	ModelContextDiplomat& modelContextDiplomat_,
	CameraContextDiplomat& cameraContextDiplomat_,
	BufferContextDiplomat& bufferContextDiplomat_,
	MaterialContextDiplomat& materialContextDiplomat_,
	LightContextDiplomat& lightContextDiplomat_
)
{
	//モデルコンテキストの代行者
	auto& modelAgent = modelContextDiplomat_.Access<ModelContext::ExecutionAgent>();
	//カメラコンテキストの代行者
	auto& cameraAgent = cameraContextDiplomat_.Access<CameraContext::ExecutionAgent>();
	//マテリアルコンテキストの代行者
	auto& materialAgent = materialContextDiplomat_.Access<MaterialContext::ExecutionAgent>();
	//ライトコンテキストの代行者
	auto& lightAgent = lightContextDiplomat_.Access<LightContext::ExecutionAgent>();


	//カメラデータのバッチング
	cameraAgent.BatchCameraData
	(
		CameraContext::ExecutionAgent::SceneContextProof{},
		sceneOutput_.WatchUsingCamera(),
		frameIndex_,
		bufferContextDiplomat_
	);

	
	//モデルデータのバッチング
	modelAgent.BatchModelData
	(
		ModelContext::ExecutionAgent::SceneContextProof{},
		frameIndex_,
		sceneOutput_.WatchModelContainer()->WatchSeparatedByModelType<Model::MeshUpdateType::kDynamic>(),
		bufferContextDiplomat_
	);

	//マテリアルデータのバッチング
	materialAgent.WriteInAllMaterialData
	(
		MaterialContext::ExecutionAgent::SceneContextProof{},
		sceneOutput_.WatchCollectedMaterialBatchFormatsArr()[UINT(Materials::UpdateType::kDynamic)],
		frameIndex_,
		bufferContextDiplomat_
	);

	//ライトデータのバッチング
	lightAgent.BatchLightData
	(
		LightContext::ExecutionAgent::SceneContextProof{},
		sceneOutput_.WatchLightContainer()->WatchContainers(),
		frameIndex_,
		bufferContextDiplomat_
	);

	//Staticなものはここでまとめて
	if (sceneOutput_.DoBatchStatics())
	{
		modelAgent.BatchModelData
		(
			ModelContext::ExecutionAgent::SceneContextProof{},
			frameIndex_,
			sceneOutput_.WatchModelContainer()->WatchSeparatedByModelType<Model::MeshUpdateType::kStatic>(),
			bufferContextDiplomat_
		);

		materialAgent.WriteInAllMaterialData
		(
			MaterialContext::ExecutionAgent::SceneContextProof{},
			sceneOutput_.WatchCollectedMaterialBatchFormatsArr()[UINT(Materials::UpdateType::kStatic)],
			frameIndex_,
			bufferContextDiplomat_
		);

	}
}

