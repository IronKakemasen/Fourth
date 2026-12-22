#pragma once
#include "../ScenePipeline/ScenePipeline.h"


class SceneContext::FrontlineSystems
{

public:

	FrontlineSystems
	(
		NexusFieldProof proof_,
		ScenePipeline::SceneController& sceneController_,
		ScenePipeline::SceneDataIOHelper& sceneDataIOHelper_
	);

	void ChangeScene(std::string const& sceneName_);
	
	//SceneDataIOHelperからのシーン用インターフェース群
	std::string GetJsonFileName(std::vector<std::string> const& subFolders_, std::string const& fileName_);
	ReadNode OpenReadNode(std::string const& jsonName_, std::vector<std::string> nest_ = {})const;
	WriteNode OpenWriteNode(std::string const& jsonName_, std::vector<std::string> nest_ = {})const;
	void Save(std::string const& jsonName_)const;
	void SaveButton(std::string const& jsonName_)const;


private:

	ScenePipeline::SceneController& sceneController;
	ScenePipeline::SceneDataIOHelper& sceneDataIOHelper;

};

