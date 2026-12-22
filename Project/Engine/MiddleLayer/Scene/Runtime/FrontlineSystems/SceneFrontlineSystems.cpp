#include "PreCompileHeader.h"
#include "SceneFrontlineSystems.h"
#include "..//ScenePipeline/SceneController/SceneController.h"


SceneContext::FrontlineSystems::FrontlineSystems
(
	NexusFieldProof proof_,
	ScenePipeline::SceneController& sceneController_,
	ScenePipeline::SceneDataIOHelper& sceneDataIOHelper_
):sceneController(sceneController_), sceneDataIOHelper(sceneDataIOHelper_)
{

}


void SceneContext::FrontlineSystems::ChangeScene(std::string const& sceneName_)
{
	sceneController.InputNextSceneName(sceneName_);
}

