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

	class MiniWindow
	{
	public:

		void ResetCurScene
		(
			SceneController& sceneController_,
			SceneLibrary& sceneLib_,
			SceneBehavior* curScene_,
			DebugContextDiplomat& debugContextDiplomat_
		);
		
	private:

	};

public:

	SceneDebugger(NexusFieldProof proof_);

	void Update
	(
		SceneController& sceneController_,
		SceneLibrary& sceneLib_,
		SceneBehavior* curScene_,
		DebugContextDiplomat& debugContextDiplomat_
	);


private:

	WorkspaceWindow workspaceWindow;
	MiniWindow miniWindow;
};

