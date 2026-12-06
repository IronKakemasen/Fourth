#include "PreCompileHeader.h"
#include "SceneDebugger.h"





SceneContext::ScenePipeline::SceneController::SceneDebugger::SceneDebugger(NexusFieldProof proof_)
{

}


void SceneContext::ScenePipeline::SceneController::SceneDebugger::Update
(
	[[maybe_unused]] SceneController& sceneController_,
	[[maybe_unused]] SceneLibrary& sceneLib_,
	[[maybe_unused]] SceneBehavior* curScene_
)
{
#ifndef NDEBUG

	//ワークスペースウィンドウにツールを展開
	workspaceWindow.ExpandDebugToolsInWindow(sceneController_, sceneLib_, curScene_);


#endif // !NDEBUG


}

