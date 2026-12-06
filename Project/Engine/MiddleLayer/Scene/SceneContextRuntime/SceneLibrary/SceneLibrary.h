#pragma once
#include "../SceneContextRuntime/ScenePipeline.h"

class SceneBehavior;

class SceneContext::ScenePipeline::SceneLibrary
{
public:

	SceneLibrary(NexusFieldProof proof_);

	void Import(std::unique_ptr<SceneBehavior>&& scene_, std::string const& sceneName_);
	SceneBehavior* Export(std::string const& sceneName_);

	std::unordered_map<std::string, std::unique_ptr<SceneBehavior>> const& WatchLib()const;

private:

	std::unordered_map<std::string, std::unique_ptr<SceneBehavior>> sceneMap;
};

