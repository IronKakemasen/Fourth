#pragma once
#include "../ScenePipeline.h"
#include "../../SceneStructure/SceneBehavior.h"

class SceneContext::ScenePipeline::SceneController
{
	class SceneDebugger;

public:

	SceneController
	(
		NexusFieldProof proof_,
		SceneLibrary& sceneLib_
	);

	~SceneController();

	void Update(DebugContextDiplomat& debugContextDiplomat_);

	//稼働中シーンの出力物を返す
	SceneBehavior::Output const& WatchCurrentSceneOutput()const;

	//シーンを切り替える
	void ChangeScene(std::string const& next_);

private:

	//シーンの制御、更新処理
	void RunScene(DebugContextDiplomat& debugContextDiplomat_);

	//現在稼働しているシーン
	SceneBehavior* curScene = nullptr;
	SceneLibrary& sceneLib;

	std::unique_ptr<SceneDebugger> sceneDebugger;
};

