#include "PreCompileHeader.h"
#include "SceneController.h"
#include "../SceneLibrary/SceneLibrary.h"
#include "SceneDebugger/SceneDebugger.h"


namespace
{
	auto const fileName = "SceneController.cpp";
}

SceneContext::ScenePipeline::SceneController::SceneController
(
	NexusFieldProof proof_,
	SceneLibrary& sceneLib_
):sceneLib(sceneLib_)
{
	sceneDebugger = std::make_unique<SceneDebugger>(proof_);
	Logger::Log("Instantiate: SceneDebugger", fileName);


}

SceneContext::ScenePipeline::SceneController::~SceneController()
{

}


void SceneContext::ScenePipeline::SceneController::Update(DebugContextDiplomat& debugContextDiplomat_)
{
	//シーンの切り替え(中に名前が入っていれば)
	ChangeScene();


	//シーンのデバッグ
	sceneDebugger->Update(*this, sceneLib, curScene, debugContextDiplomat_);

	//シーンの更新処理を呼ぶ
	RunScene(debugContextDiplomat_);
}

void SceneContext::ScenePipeline::SceneController::RunScene(DebugContextDiplomat& debugContextDiplomat_)
{
	curScene->Update(debugContextDiplomat_);

}

void SceneContext::ScenePipeline::SceneController::InputNextSceneName(std::string const& next_)
{
	nextSceneName = next_;
}

void SceneContext::ScenePipeline::SceneController::ChangeScene()
{
	//移行するシーン名が空ならリターン
	if (nextSceneName.size() == 0) return;

	curScene = sceneLib.Export(nextSceneName);
	ErrorMessageOutput::Assert::DetectError
	(
		curScene,
		nextSceneName + "で検索したシーンがぬるです",
		fileName
	);

	Logger::ConsoleLog<Logger::kInfo>("Changed Scene -> " + nextSceneName);

	//切り替えた先のシーンのリセットを呼ぶ
	curScene->Reset();

	nextSceneName.clear();
}


SceneBehavior::Output const& SceneContext::ScenePipeline::SceneController::WatchCurrentSceneOutput()const
{
	return curScene->WatchSceneOutput();
}
