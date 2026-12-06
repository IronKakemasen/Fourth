#include "PreCompileHeader.h"
#include "CameraDebugger.h"


CameraContext::FrontlineSystems::CameraController::CameraDebugger::CameraDebugger(NexusFieldProof proof_)
{

}

void CameraContext::FrontlineSystems::CameraController::CameraDebugger::Update
(
	[[maybe_unused]]std::unordered_map<StructuredBufferCameraData::SocketTag, CameraBehavior*>& socketedCameraMap_,
	[[maybe_unused]]CameraLibrary& cameraLibrary_,
	[[maybe_unused]]SceneDebugInterface& debugInterface_,
	[[maybe_unused]]DebugContextDiplomat& debugContextDiplomat_
)
{
#ifndef NDEBUG

	//ワークスペースウィンドウに作成したツールを展開する
	workspaceWindow.ExpandDebugToolsInWorkspaceWindow
	(
		socketedCameraMap_,
		cameraLibrary_
	);

	//ヒエラルキーウィンドウにカメラの名前を登録する
	hierarchyWindow.AddCameraNameToHierarchyWindow
	(
		socketedCameraMap_,
		cameraLibrary_,
		debugContextDiplomat_
	);


	//インスペクターウィンドウでフォーカスされたカメラのデバッグ表示
	inspectorWindow.ShowCameraInfoInInspector
	(
		socketedCameraMap_,
		cameraLibrary_,
		debugInterface_,
		debugContextDiplomat_
	);

#endif

}



