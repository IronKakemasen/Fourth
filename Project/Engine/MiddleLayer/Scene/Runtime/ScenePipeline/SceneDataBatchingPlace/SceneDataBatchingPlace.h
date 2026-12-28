#pragma once
#include "../ScenePipeline.h"


class SceneContext::ScenePipeline::SceneDataBatchingPlace
{
public:

	//カメラやモデル、ライトなどのそのシーンで使用しているデータのバッチング場
	void BatchingPlace
	(
		UINT const frameIndex_,
		SceneBehavior::Output const& sceneOutput_,
		ModelContextDiplomat& modelContextDiplomat_,
		CameraContextDiplomat& cameraContextDiplomat_,
		BufferContextDiplomat& bufferContextDiplomat_,
		MaterialContextDiplomat& materialContextDiplomat_,
		LightContextDiplomat& lightContextDiplomat_
	);

};

