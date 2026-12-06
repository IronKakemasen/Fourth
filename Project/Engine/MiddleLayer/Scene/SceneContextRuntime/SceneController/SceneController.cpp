#include "PreCompileHeader.h"
#include "SceneController.h"
#include "../SceneLibrary/SceneLibrary.h"
#include "SceneDebugger/SceneDebugger.h"


SceneContext::ScenePipeline::SceneController::SceneController
(
	NexusFieldProof proof_,
	SceneLibrary& sceneLib_
):sceneLib(sceneLib_)
{
	sceneDebugger = std::make_unique<SceneDebugger>(proof_);
	Logger::Log("Instantiate: SceneDebugger", "SceneController.cpp");


}

SceneContext::ScenePipeline::SceneController::~SceneController()
{

}


void SceneContext::ScenePipeline::SceneController::Update(DebugContextDiplomat& debugContextDiplomat_)
{
	//シーンのデバッグ
	sceneDebugger->Update(*this, sceneLib, curScene);

	//シーンの更新処理を呼ぶ
	RunScene(debugContextDiplomat_);
}

void SceneContext::ScenePipeline::SceneController::RunScene(DebugContextDiplomat& debugContextDiplomat_)
{
	curScene->Update(debugContextDiplomat_);

}

void SceneContext::ScenePipeline::SceneController::ChangeScene(std::string const& next_)
{
	curScene = sceneLib.Export(next_);
	Logger::ConsoleLog<Logger::kInfo>("Changed Scene -> " + next_);
}

SceneBehavior::Output const& SceneContext::ScenePipeline::SceneController::WatchCurrentSceneOutput()const
{
	return curScene->WatchSceneOutput();
}
