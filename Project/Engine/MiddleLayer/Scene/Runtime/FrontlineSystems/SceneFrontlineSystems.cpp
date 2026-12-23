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


std::string SceneContext::FrontlineSystems::GetJsonFileName(std::vector<std::string> const& subFolders_, std::string const& fileName_)const
{
	return sceneDataIOHelper.GetJsonFileName(subFolders_, fileName_);
}

ReadNode SceneContext::FrontlineSystems::OpenReadNode(std::string const& jsonName_, std::vector<std::string> const& nest_)const
{
	return sceneDataIOHelper.OpenReadNode(jsonName_, nest_);
}

WriteNode SceneContext::FrontlineSystems::OpenWriteNode(std::string const& jsonName_, std::vector<std::string> const& nest_)const
{
	return sceneDataIOHelper.OpenWriteNode(jsonName_, nest_);
}

void SceneContext::FrontlineSystems::Save(std::string const& jsonName_)const
{
	sceneDataIOHelper.Save(jsonName_);
}

void SceneContext::FrontlineSystems::SaveButton(std::string const& jsonName_)const
{
	sceneDataIOHelper.SaveButton(jsonName_);
}
