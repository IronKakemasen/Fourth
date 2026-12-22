#pragma once
#include "../ScenePipeline.h"
#include "../../../SceneStructure/SceneBehavior.h"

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

	void Update
	(
		SceneDataIOHelper& sceneDataIOHelper_,
		DebugContextDiplomat& debugContextDiplomat_
	);

	//稼働中シーンの出力物を返す
	SceneBehavior::Output const& WatchCurrentSceneOutput()const;

	//切り替え先のシーンを指定する
	void InputNextSceneName(std::string const& next_);

private:

	//実際にシーンを切り替える
	void ChangeScene(SceneDataIOHelper& sceneDataIOHelper_);

	//シーンの制御、更新処理
	void RunScene(DebugContextDiplomat& debugContextDiplomat_);

	//現在稼働しているシーン
	SceneBehavior* curScene = nullptr;
	SceneLibrary& sceneLib;

	//切り替える先のシーン名のキャッシュ。シーンの実際の切り替えを、フレームの先頭で行いたいので
	std::string nextSceneName{};

	std::unique_ptr<SceneDebugger> sceneDebugger;
};

