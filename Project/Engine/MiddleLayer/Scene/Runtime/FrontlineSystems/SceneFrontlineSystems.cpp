#include "PreCompileHeader.h"
#include "SceneFrontlineSystems.h"
#include "..//ScenePipeline/SceneController/SceneController.h"
#include "../ScenePipeline/SceneDataIOHelper/SceneDataIOHelper.h"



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


std::string SceneContext::FrontlineSystems::GetJsonFileName(std::vector<std::string> const& subFolders_, std::string const& fileName_)
{
	return sceneDataIOHelper.GetJsonFileName(subFolders_, fileName_);
}
