#pragma once
#include "../../SceneCreator/SceneCreator.h"


class BufferContextDiplomat;

class SceneContext::ScenePipeline
{
	//そのシーンで使用しているデータのバッチング場
	class SceneDataBatchingPlace;
	//シーンのユニークを管理
	class SceneLibrary;

public:

	//ランタイムでシーンの制御を行う
	class SceneController;
	//シーンデータのinOutのインターフェースを用意する
	class SceneDataIOHelper;

	ScenePipeline(NexusFieldProof proof_);
	~ScenePipeline();

	SceneBehavior::Output const& WatchCurSceneOutput(AgentKey key_);

	//更新処理の呼び出しは代行でやってもらう
	void Update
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
		MaterialContextDiplomat& materialContextDiplomat_,
		LightContextDiplomat& lightContextDiplomat_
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
		MaterialContextDiplomat& materialContextDiplomat_,
		InputContextDiplomat& inputContextDiplomat_,
		FrameContextDiplomat& frameContextDiplomat_,
		AudioContextDiplomat& audioContextDiplomat_,
		LightContextDiplomat& lightContextDiplomat_
	)
	{
		SceneCreator sceneCreator;

		//SceneDataIOHelperがシーン名を記録する
		RegisterSceneName(sceneName_);

		//シーンの作成から、そのシーンの初期化までこの中で行っている
		std::unique_ptr<SceneType> scene = sceneCreator.Create<SceneType>
		(
			sceneName_,
			frontlineSystems.get(),
			cameraContextDiplomat_,
			modelContextDiplomat_,
			gameObjectContextDiplomat_,
			materialContextDiplomat_,
			inputContextDiplomat_,
			frameContextDiplomat_,
			audioContextDiplomat_,
			lightContextDiplomat_
		);

		ImportScene(std::move(scene), sceneName_);

		Logger::Log("Instantiate: " + sceneName_, "ScenePipeline.h");
	}

	//全てのシーンを作成した後に呼ぶ、シーンパイプラインの初期化
	void Init(NexusFieldProof proof_, AgentKey key_);


private:

	void ImportScene(std::unique_ptr<SceneBehavior>&& scene_, std::string const& sceneName_);
	void RegisterSceneName(std::string const& sceneName_);

	std::unique_ptr<SceneLibrary> sceneLibrary;
	std::unique_ptr<SceneController> sceneController;
	std::unique_ptr<FrontlineSystems> frontlineSystems;
	std::unique_ptr<SceneDataIOHelper> sceneDataIOHelper;

};

