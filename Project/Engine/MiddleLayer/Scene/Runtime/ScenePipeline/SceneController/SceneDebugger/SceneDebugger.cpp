#include "PreCompileHeader.h"
#include "SceneDebugger.h"





SceneContext::ScenePipeline::SceneController::SceneDebugger::SceneDebugger(NexusFieldProof proof_)
{

}


void SceneContext::ScenePipeline::SceneController::SceneDebugger::Update
(
	[[maybe_unused]] SceneController& sceneController_,
	[[maybe_unused]] SceneLibrary& sceneLib_,
	[[maybe_unused]] SceneBehavior* curScene_,
	[[maybe_unused]] SceneDataIOHelper& sceneDataIOHelper_,
	[[maybe_unused]] DebugContextDiplomat& debugContextDiplomat_

)
{
#ifndef NDEBUG

	//ファイルのセーブショートカット、警告など
	fileSaver.Update(sceneDataIOHelper_, curScene_);

	//ワークスペースウィンドウにツールを展開
	workspaceWindow.ExpandDebugToolsInWindow(sceneController_, sceneLib_, curScene_, sceneDataIOHelper_);

	//ミニウィンドウでの操作を反映(リセット)
	miniWindow.ResetCurScene(sceneController_, sceneLib_, curScene_, debugContextDiplomat_);


#endif // !NDEBUG


}

