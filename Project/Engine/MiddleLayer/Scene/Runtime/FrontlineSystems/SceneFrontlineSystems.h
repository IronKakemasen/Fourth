#pragma once
#include "../ScenePipeline/ScenePipeline.h"


class SceneContext::FrontlineSystems
{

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

