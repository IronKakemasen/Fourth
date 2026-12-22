#include "PreCompileHeader.h"
#include "SceneLibrary.h"
#include "../../../SceneStructure/SceneBehavior.h"

namespace
{
	auto const fileName = "SceneLibrary.cpp";
}

SceneContext::ScenePipeline::SceneLibrary::SceneLibrary(NexusFieldProof proof_)
{

}

void SceneContext::ScenePipeline::SceneLibrary::Import(std::unique_ptr<SceneBehavior>&& scene_, std::string const& sceneName_)
{
#ifndef NDEBUG

	ErrorMessageOutput::Assert::DetectError
	(
		sceneMap.find(sceneName_) == sceneMap.end(),
		sceneName_ + "←名前被りです",
		fileName
	);

#endif

	Logger::Log("Import Scene: " + sceneName_, fileName);
	sceneMap[sceneName_] = std::move(scene_);
}

SceneBehavior* SceneContext::ScenePipeline::SceneLibrary::Export(std::string const& sceneName_)
{
#ifdef _DEBUG

	ErrorMessageOutput::Assert::DetectError
	(
		sceneMap.find(sceneName_) != sceneMap.end(),
		sceneName_ + "こんな名前のSceneは作成されていない",
		fileName
	);

	ErrorMessageOutput::Assert::DetectError
	(
		sceneMap[sceneName_].get(),
		sceneName_ + "nullptrやんけ(エンジン)",
		fileName
	);
#endif // _DEBUG

	return sceneMap[sceneName_].get();
}

std::unordered_map<std::string, std::unique_ptr<SceneBehavior>> const& SceneContext::ScenePipeline::SceneLibrary::WatchLib()const
{
	return sceneMap;
}
