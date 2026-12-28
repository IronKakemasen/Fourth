#include "PreCompileHeader.h"
#include "ScenePipeline.h"
#include "SceneController/SceneController.h"
#include "SceneDataBatchingPlace/SceneDataBatchingPlace.h"
#include "SceneLibrary/SceneLibrary.h"
#include "../FrontlineSystems/SceneFrontlineSystems.h"
#include "SceneDataIOHelper/SceneDataIOHelper.h"

namespace
{
	auto const fileName = "ScenePipeline.cpp";
}


SceneContext::ScenePipeline::ScenePipeline(NexusFieldProof proof_)
{
	sceneLibrary = std::make_unique<SceneLibrary>(proof_);
	Logger::Log("Instantiate: SceneLibrary", fileName);

	sceneController = std::make_unique<SceneController>(proof_, *sceneLibrary);
	Logger::Log("Instantiate: SceneController", fileName);

	sceneDataIOHelper = std::make_unique<SceneDataIOHelper>(proof_);
	Logger::Log("Instantiate: SceneDataIOHelper", fileName);

	frontlineSystems = std::make_unique<FrontlineSystems>(proof_,*sceneController,*sceneDataIOHelper);
	Logger::Log("Instantiate: FrontlineSystems", fileName);

}

SceneContext::ScenePipeline::~ScenePipeline()
{

}

SceneBehavior::Output const& SceneContext::ScenePipeline::WatchCurSceneOutput(AgentKey key_)
{
	return sceneController->WatchCurrentSceneOutput();
}

void SceneContext::ScenePipeline::ImportScene(std::unique_ptr<SceneBehavior>&& scene_, std::string const& sceneName_)
{
	sceneLibrary->Import(std::move(scene_), sceneName_);


	//スタートアップシーンを設定
#ifdef _DEBUG

	if (sceneName_ == ProjectConfig::Window::FirstSceneDebug())
	{
		sceneController->InputNextSceneName(sceneName_);
	}

#else

	if (sceneName_ == ProjectConfig::Window::FirstSceneRelease())
	{
		sceneController->InputNextSceneName(sceneName_);
	}

#endif // DEBUG

}

void SceneContext::ScenePipeline::RegisterSceneName(std::string const& sceneName_)
{
	//ゲームオブジェクトなどの初期化フェーズが終わるまで、作成中のシーン名をセットしておく
	sceneDataIOHelper->ChangeSceneName(sceneName_);

	//全シーン名を記録する必要があるため
	sceneDataIOHelper->RegisterSceneName(sceneName_);
}


void SceneContext::ScenePipeline::Update
(
	NexusFieldProof proof_,
	AgentKey key_,
	DebugContextDiplomat& debugContextDiplomat_
)
{
	//シーンの制御、更新処理
	sceneController->Update(*sceneDataIOHelper,debugContextDiplomat_);
}

void SceneContext::ScenePipeline::BatchSceneData
(
	NexusFieldProof proof_,
	AgentKey key_,
	UINT const frameIndex_,
	ModelContextDiplomat& modelContextDiplomat_,
	CameraContextDiplomat& cameraContextDiplomat_,
	BufferContextDiplomat& bufferContextDiplomat_,
	MaterialContextDiplomat& materialContextDiplomat_,
	LightContextDiplomat& lightContextDiplomat_
)
{
	//シーンで使用したデータのバッチング
	SceneDataBatchingPlace sceneDataBatchingPlace;
	sceneDataBatchingPlace.BatchingPlace
	(
		frameIndex_,
		sceneController->WatchCurrentSceneOutput(),
		modelContextDiplomat_,
		cameraContextDiplomat_,
		bufferContextDiplomat_,
		materialContextDiplomat_,
		lightContextDiplomat_
	);
}


void SceneContext::ScenePipeline::Init(NexusFieldProof proof_, AgentKey key_)
{
	sceneDataIOHelper->InputAllSceneJsonFileNames();
}
