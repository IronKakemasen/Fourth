#pragma once
#include "../CameraController.h"

class CameraNodeEditor;

class CameraContext::FrontlineSystems::CameraController::CameraDebugger
{
public:

	CameraDebugger(NexusFieldProof proof_);

	void Update
	(
		std::unordered_map<StructuredBufferCameraData::SocketTag, CameraBehavior*>& cameraMap_,
		CameraLibrary& cameraLibrary_,
		SceneDebugInterface& debugInterface_,
		DebugContextDiplomat& debugContextDiplomat_
	);

private:

	class WorkspaceWindow
	{
	public:

		WorkspaceWindow();
		~WorkspaceWindow();

		//ワークスペースウィンドウにカメラのツールを定義する
		void ExpandDebugToolsInWorkspaceWindow
		(
			std::unordered_map<StructuredBufferCameraData::SocketTag, CameraBehavior*>& socketedCameraMap_,
			CameraLibrary& cameraLibrary_
		);

	private:

		//ツール：カメラ切り替え
		void ChangeCamera
		(
			std::unordered_map<StructuredBufferCameraData::SocketTag, CameraBehavior*>& socketedCameraMap_,
			CameraLibrary& cameraLibrary_
		);

		std::unique_ptr<CameraNodeEditor> cameraNodeEditor;
	};

	class HierarchyWindow
	{
	public:

		//ヒエラルキーウィンドウにカメラの名前を登録する
		//ゲームオブジェクトのときと違って、母数が少ないのでカメラの更新処理とは別にここで１ループします
		void AddCameraNameToHierarchyWindow
		(
			std::unordered_map<StructuredBufferCameraData::SocketTag, CameraBehavior*>& socketedCameraMap_,
			CameraLibrary& cameraLibrary_,
			DebugContextDiplomat& debugContextDiplomat_
		);

	};

	class InspectorWindow
	{
	public:

		//フォーカスされたカメラの情報をインスペクターウィンドウに描画する
		void ShowCameraInfoInInspector
		(
			std::unordered_map<StructuredBufferCameraData::SocketTag, CameraBehavior*>& socketedCameraMap_,
			CameraLibrary& cameraLibrary_,
			SceneDebugInterface& debugInterface_,
			DebugContextDiplomat& debugContextDiplomat_
		);

	private:

		//カメラ共通のデバッグ表示
		void CommonDebug(std::unordered_map<StructuredBufferCameraData::SocketTag, CameraBehavior*>& socketedCameraMap_);

		//継承先カメラ固有のデバッグ表示
		void UniqueDebug(SceneDebugInterface& debugInterface_);

		//カメラを検索する。無かったら止まるかヌルがfocusedCameraに入ります
		void FindFocusedCamera
		(
			CameraLibrary& cameraLibrary_,
			std::string const& dstName_
		);

		//フォーカス中のカメラのソケット名を返す
		std::string GetSocketName(std::unordered_map<StructuredBufferCameraData::SocketTag, CameraBehavior*>& socketedCameraMap_);

		//フォーカスされているカメラとカメラ名、その接続されているソケット名のキャッシュ
		//検索するコストを省くため
		std::string focusedCameraName{};
		CameraBehavior* focusedCamera = nullptr;

	};

	WorkspaceWindow workspaceWindow;
	InspectorWindow inspectorWindow;
	HierarchyWindow hierarchyWindow;
};

