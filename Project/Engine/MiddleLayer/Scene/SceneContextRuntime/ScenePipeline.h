#pragma once
#include "../SceneCreator/SceneCreator.h"

//外部
#include "../../../LowerLayer/Resource/Model/ModelContextRuntime/ModelFrontlineSystems/RenderStateKey.h"

class BufferContextDiplomat;


class Model;
struct RenderStateKey;

class SceneContext::ScenePipeline
{
	//ランタイムでシーンの制御を行う
	class SceneController;
	//そのシーンで使用しているデータのバッチング場
	class SceneDataBatchingPlace;
	//シーンのユニークを保管
	class SceneLibrary;
	//シーンの前線システム
	class FrontlineSystems;

public:

	ScenePipeline(NexusFieldProof proof_);
	~ScenePipeline();

	SceneBehavior::Output const& WatchCurSceneOutput(AgentKey key_);

	//シーンの更新処理を呼ぶ
	//更新処理の呼び出しは代行でやってもらう
	void Run
	(
		NexusFieldProof proof_ ,
		AgentKey key_,
		DebugContextDiplomat& debugContextDiplomat_
	);

	//シーンデータのバッチングを行う
	void BatchSceneData
	(
		NexusFieldProof proof_,
		AgentKey key_,
		UINT const frameIndex_,
		ModelContextDiplomat& modelContextDiplomat_,
		CameraContextDiplomat& cameraContextDiplomat_,
		BufferContextDiplomat& bufferContextDiplomat_,
		MaterialContextDiplomat& materialContextDiplomat_
	);


	//シーンを作成する
	//エンジンインターフェースの初期化で呼び出される
	template<typename SceneType>
	void CreateScene
	(
		AgentKey key_,
		std::string const& sceneName_,
		CameraContextDiplomat& cameraContextDiplomat_,
		ModelContextDiplomat& modelContextDiplomat_,
		GameObjectContextDiplomat& gameObjectContextDiplomat_,
		MaterialContextDiplomat& materialContextDiplomat_
	)
	{
		SceneCreator sceneCreator;

		//シーンの作成から、そのシーンの初期化までこの中で行っている
		std::unique_ptr<SceneType> scene = sceneCreator.Create<SceneType>
		(
			sceneName_,
			cameraContextDiplomat_,
			modelContextDiplomat_,
			gameObjectContextDiplomat_,
			materialContextDiplomat_
		);

		ImportScene(std::move(scene), sceneName_);

		Logger::Log("Instantiate: " + sceneName_, "ScenePipeline.h");
	}

private:

	void ImportScene(std::unique_ptr<SceneBehavior>&& scene_, std::string const& sceneName_);

	std::unique_ptr<SceneLibrary> sceneLibrary;
	std::unique_ptr<SceneController> sceneController;

};

