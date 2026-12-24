#include "PreCompileHeader.h"
#include "SceneDataIOHelper.h"


//外部
#include "RegistryLoader/RegistryLoader.h"
#include "StringProcessing/StringProcessing.h"

#include "ImGuiInterface.h"

SceneContext::ScenePipeline::SceneDataIOHelper::SceneDataIOHelper(NexusFieldProof proof_)
{

}

void SceneContext::ScenePipeline::SceneDataIOHelper::ChangeSceneName(std::string const& curSceneName_)
{
	curSceneName = curSceneName_;
}

ReadNode SceneContext::ScenePipeline::SceneDataIOHelper::OpenReadNode
(
	std::string const& jsonName_,
	std::vector<std::string> const& nest_
)const
{
	return Miyajison::Get()->OpenRead(jsonName_, nest_);
}

WriteNode SceneContext::ScenePipeline::SceneDataIOHelper::OpenWriteNode
(
	std::string const& jsonName_,
	std::vector<std::string> const& nest_
)const
{
	return Miyajison::Get()->OpenWrite(jsonName_, nest_);
}

void SceneContext::ScenePipeline::SceneDataIOHelper::Save(std::string const& jsonName_)const
{
	Miyajison::Get()->Save(jsonName_);
}

void SceneContext::ScenePipeline::SceneDataIOHelper::SaveButton(std::string const& jsonName_)const
{
	if (ImGuiInterface::Button(("Save##" + jsonName_).c_str()))
	{
		Save(jsonName_);
	}

	ImGuiInterface::TextColored
	(
		ImGuiInterface::Color<ImGuiInterface::kGreen>(),
		(": \"" + jsonName_ + "\"").c_str()
	);

}


std::string SceneContext::ScenePipeline::SceneDataIOHelper::GetJsonFileName
(
	std::vector<std::string> const& subFolders_,
	std::string const& fileName_
)const
{
	std::string jsonFileName = curSceneName;
	for (auto const& subFolder : subFolders_)
	{
		jsonFileName += "/" + subFolder;
	}

	jsonFileName += "/" + fileName_;

	return jsonFileName;
}

void SceneContext::ScenePipeline::SceneDataIOHelper::RegisterSceneName(std::string const& sceneName_)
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

std::map<std::string, std::vector<std::string>> const& SceneContext::ScenePipeline::SceneDataIOHelper::WatchAllSceneJsonNames() const
{
	return allSceneJsonNames;
}


void SceneContext::ScenePipeline::SceneDataIOHelper::SaveScene(std::string const& sceneName_)const
{
	auto it = allSceneJsonNames.find(sceneName_);

	ErrorMessageOutput::Assert::DetectError
	(
		it != allSceneJsonNames.end(),
		sceneName_ + "こんなやつぁ知らねぇ(えんじんのせい)",
		"SceneDataIOHelper.cpp"
	);

	UINT dirtyCnt{};
	for (auto const& jsonFileName : it->second)
	{
		if (Miyajison::Get()->IsDirty(jsonFileName)) dirtyCnt++;

		Save(jsonFileName);
	}

	if (dirtyCnt > 0) 
	{
		Logger::ConsoleLog<Logger::kSystemLike>
			("Saved: \"" + sceneName_ + "\" " + std::to_string(dirtyCnt) + " Items");
	}

}
