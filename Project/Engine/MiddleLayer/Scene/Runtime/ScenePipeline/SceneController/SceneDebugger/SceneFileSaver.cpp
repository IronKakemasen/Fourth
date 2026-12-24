#include "SceneDebugger.h"
#include "../../SceneDataIOHelper/SceneDataIOHelper.h"


//外部
#include "../../../../../../LowerLayer/Platform/Input/Runtime/FrontlineSystems/InputFrontlineSystems.h"


void SceneContext::ScenePipeline::SceneController::SceneDebugger::FileSaver::Update
(
	SceneDataIOHelper& sceneDataIOHelper_,
	SceneBehavior* curScene_
)
{
	SaveSceneFile(sceneDataIOHelper_, curScene_);
}

void SceneContext::ScenePipeline::SceneController::SceneDebugger::FileSaver::SaveSceneFile
(
	SceneDataIOHelper& sceneDataIOHelper_,
	SceneBehavior* curScene_
)
{
	//Cntr + S で稼働中シーンのファイルをすべてセーブする
	if (curScene_->GetSystem<InputContext::FrontlineSystems>()->Action(kActionSaveScene))
	{
		sceneDataIOHelper_.SaveScene(curScene_->WatchSceneName());
	}

}

