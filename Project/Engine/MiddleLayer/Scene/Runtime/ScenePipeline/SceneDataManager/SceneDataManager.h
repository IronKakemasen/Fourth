#pragma once
#include "../ScenePipeline.h"



class SceneContext::ScenePipeline::SceneDataManager
{
public:
	
	SceneDataManager(NexusFieldProof proof_);

	void ChangeSceneName(std::string const& curSceneName_);

private:

	//ジェーソンファイルを指定するときにシーン名が必要になるので
	std::string curSceneName{};

};

