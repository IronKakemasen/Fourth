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
	
	//稼働中シーンのジェーソンファイル名を取得する
	std::string GetJsonFileName(std::vector<std::string> const& subFolders_, std::string const& fileName_);


private:

	ScenePipeline::SceneController& sceneController;
	ScenePipeline::SceneDataIOHelper& sceneDataIOHelper;

};

