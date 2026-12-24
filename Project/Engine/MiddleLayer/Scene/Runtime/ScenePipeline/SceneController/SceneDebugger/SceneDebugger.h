#pragma once
#include "../SceneController.h"

class SceneContext::ScenePipeline::SceneController::SceneDebugger
{
	class FileSaver
	{
	public:

		void Update
		(
			SceneDataIOHelper& sceneDataIOHelper_,
			SceneBehavior* curScene_
		);

	private:

		//シーンのファイルをセーブする
		void SaveSceneFile
		(
			SceneDataIOHelper& sceneDataIOHelper_,
			SceneBehavior* curScene_
		);

		//セーブシーンのアクション名
		static inline std::string const kActionSaveScene = "SaveScene";
	};

	class WorkspaceWindow
	{
	public:

		//ワークスペースウィンドウにシーンのツールを展開する
		void ExpandDebugToolsInWindow
		(
			SceneController& sceneController_,
			SceneLibrary& sceneLib_,
			SceneBehavior* curScene_,
			SceneDataIOHelper& sceneDataIOHelper_
		);

	private:

		//シーン切り替えツール
		void ToolChangeScene
		(
			SceneController& sceneController_,
			SceneLibrary& sceneLib_,
			SceneBehavior* curScene_
		);

		//シーンのファイル保存ツール
		void SaveSceneFiles
		(
			SceneController& sceneController_,
			SceneDataIOHelper& sceneDataIOHelper_
		);

		std::vector<std::string> dirtyList;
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
		SceneDataIOHelper& sceneDataIOHelper_,
		DebugContextDiplomat& debugContextDiplomat_
	);


private:

	WorkspaceWindow workspaceWindow;
	MiniWindow miniWindow;
	FileSaver fileSaver;
};

