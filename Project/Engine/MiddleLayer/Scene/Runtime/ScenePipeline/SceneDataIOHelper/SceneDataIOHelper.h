#pragma once
#include "../ScenePipeline.h"



class SceneContext::ScenePipeline::SceneDataIOHelper
{
public:
	
	SceneDataIOHelper(NexusFieldProof proof_);

	//稼働中のシーン名に合わせる
	void ChangeSceneName(std::string const& curSceneName_);

private:

	//ジェーソンファイルを指定するときにシーン名が必要になるので
	std::string curSceneName{};

};

