#include "PreCompileHeader.h"
#include "SceneDataIOHelper.h"



//外部
#include "RegistryLoader/RegistryLoader.h"
#include "StringProcessing/StringProcessing.h"


SceneContext::ScenePipeline::SceneDataIOHelper::SceneDataIOHelper(NexusFieldProof proof_)
{

}

void SceneContext::ScenePipeline::SceneDataIOHelper::ChangeSceneName(std::string const& curSceneName_)
{
	curSceneName = curSceneName_;
}

std::string SceneContext::ScenePipeline::SceneDataIOHelper::GetJsonFileName
(
	std::vector<std::string> const& subFolders_,
	std::string const& fileName_
)
{
	std::string jsonFileName = curSceneName;
	for (auto const& subFolder : subFolders_)
	{
		jsonFileName += "/" + subFolder;
	}

	jsonFileName += "/" + fileName_;

	return jsonFileName;
}

void SceneContext::ScenePipeline::SceneDataIOHelper::InputSceneName(std::string const& sceneName_)
{
	allSceneJsonNames[sceneName_];
}

void SceneContext::ScenePipeline::SceneDataIOHelper::InputAllSceneJsonFileNames()
{
	auto jsonNameRegistry = RegistryLoader::LoadRegistryKeys<RegistryLoader::FileType::kJsonFiles>();

	//シーン名がプレフィクスとしてついているはずなので、それでシーンに関するジェーソンファイルなのか照会する
	for (auto const& jsonName : jsonNameRegistry)
	{
		for (auto const& [sceneName, sceneJsonNames] : allSceneJsonNames)
		{
			std::string prefix = StringProcessing::FetchBefore(jsonName, '/');
			
			if (prefix == sceneName)
			{
				allSceneJsonNames[sceneName].emplace_back(jsonName);
			}
		}
	}

	Logger::Log("Input All Scene Json File Names", "SceneDataIOHelper.cpp");
}

