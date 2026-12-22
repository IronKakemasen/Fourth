#include "PreCompileHeader.h"
#include "SceneFrontlineSystems.h"
#include "..//ScenePipeline/SceneController/SceneController.h"


SceneContext::FrontlineSystems::FrontlineSystems
(
	NexusFieldProof proof_,
	ScenePipeline::SceneController& sceneController_
):sceneController(sceneController_)
{

}


void SceneContext::FrontlineSystems::ChangeScene(std::string const& sceneName_)
{
	sceneController.InputNextSceneName(sceneName_);
}

