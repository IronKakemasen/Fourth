#pragma once
#include "../SceneController.h"

class SceneContext::ScenePipeline::SceneController::SceneDebugger
{
	class WorkspaceWindow
	{
	public:

		//ワークスペースウィンドウにシーンのツールを展開する
		void ExpandDebugToolsInWindow
		(
			SceneController& sceneController_,
			SceneLibrary& sceneLib_,
			SceneBehavior* curScene_
		);


	private:

		//シーン切り替えツール
		void ToolChangeScene
		(
			SceneController& sceneController_,
			SceneLibrary& sceneLib_,
			SceneBehavior* curScene_
		);
	};

public:

	SceneDebugger(NexusFieldProof proof_);

	void Update
	(
		SceneController& sceneController_,
		SceneLibrary& sceneLib_,
		SceneBehavior* curScene_

	);


private:

	WorkspaceWindow workspaceWindow;
};

