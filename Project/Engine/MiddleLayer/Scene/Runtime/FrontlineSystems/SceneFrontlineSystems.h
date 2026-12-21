#pragma once
#include "../ScenePipeline.h"


class SceneContext::FrontlineSystems
{
	//シーンデータの管理を行う
	class SceneDataManager;

public:

	FrontlineSystems
	(
		NexusFieldProof proof_,
		ScenePipeline::SceneController& sceneController_
	);

	void ChangeScene(std::string const& sceneName_);


private:

	ScenePipeline::SceneController& sceneController;

};

