#include "PreCompileHeader.h"
#include "CameraDebugger.h"
#include "../../CameraLibrary/CameraLibrary.h"


//外部
#include "ImGuiInterface.h"
#include "../../../../../../LowerLayer/DebugSystem/DebugContextDiplomats.h"
#include "../../../../../../LowerLayer/DebugSystem/ImGuiDebugger/InspectorWindow/InspectorWindow.h"


CameraContext::FrontlineSystems::CameraController::CameraDebugger::CameraDebugger(NexusFieldProof proof_)
{

}

void CameraContext::FrontlineSystems::CameraController::CameraDebugger::Update
(
	[[maybe_unused]]std::unordered_map<CameraSocket::SocketTag, CameraBehavior*>& socketedCameraMap_,
	[[maybe_unused]]CameraLibrary& cameraLibrary_,
	[[maybe_unused]]DebugContextDiplomat& debugContextDiplomat_
)
{
#ifndef NDEBUG

	//ヒエラルキーウィンドウにカメラの名前を登録する
	AddCameraNameToHierarchyWindow
	(
		socketedCameraMap_,
		cameraLibrary_,
		debugContextDiplomat_
	);


	//インスペクターウィンドウでフォーカスされたカメラのデバッグ表示
	ShowCameraInfoInInspector
	(
		socketedCameraMap_,
		cameraLibrary_,
		debugContextDiplomat_
	);

#endif

}

void CameraContext::FrontlineSystems::CameraController::CameraDebugger::ShowCameraInfoInInspector
(
	std::unordered_map<CameraSocket::SocketTag, CameraBehavior*>& socketedCameraMap_,
	CameraLibrary& cameraLibrary_,
	DebugContextDiplomat& debugContextDiplomat_
)
{

	//デバッグエージェントから現在、ヒエラルキーウィンドウでフォーカスしている名前を教えてもらう
	auto& debugAgent = debugContextDiplomat_.Access<DebugContext::ExecutionAgent>();
	auto const& currentFocusedNameTag =
		debugAgent.WatchCurrentFocusedNameTag(DebugContext::ExecutionAgent::InspectorWindowWriterLicence{});

	//そもそもゲームオブジェクトをフォーカスしていないなかったり、
	//名前入ってなかったらリターン
	if
	(
		currentFocusedNameTag.first != DebugContext::ImGuiDebugger::InspectorDealClasses::kCamera ||
		currentFocusedNameTag.second.size() == 0
	) return;

	//検索して名前がヒットしなくてもリターン
	auto* camera = FindFocusedCamera(cameraLibrary_, currentFocusedNameTag.second);
	if (!camera) return;

	ImGuiInterface::Window inspectorWindow
	(
		DebugContext::ImGuiDebugger::InspectorWindow::kWindowName,
		DebugContext::ImGuiDebugger::InspectorWindow::kWindowAttach
	);

	ImGuiInterface::Text("");


}

void CameraContext::FrontlineSystems::CameraController::CameraDebugger::CommonDebug
(
	CameraBehavior* dstCamera_,
	std::unordered_map<CameraSocket::SocketTag, CameraBehavior*>& socketedCameraMap_
)
{
	
}


CameraBehavior* CameraContext::FrontlineSystems::CameraController::CameraDebugger::FindFocusedCamera
(
	CameraLibrary& cameraLibrary_, 
	std::string const& dstName_
)
{
	return cameraLibrary_.Export(dstName_);
}

void CameraContext::FrontlineSystems::CameraController::CameraDebugger::AddCameraNameToHierarchyWindow
(
	std::unordered_map<CameraSocket::SocketTag, CameraBehavior*>& socketedCameraMap_,
	CameraLibrary& cameraLibrary_,
	DebugContextDiplomat& debugContextDiplomat_
)
{
	//デバッグエージェントでヒエラルキーウィンドウにカメラの名前を登録する
	auto& debugAgent = debugContextDiplomat_.Access<DebugContext::ExecutionAgent>();

	//更新する必要があるカメラ(描画のために使用しているカメラ)の更新処理を呼ぶ
	//ソケットに接続されているカメラはアクティブ、そうでないのが非アクティブ
	auto const& cameraLib = cameraLibrary_.RefCameraLibrary();
	for (auto& [socketType, cameraConnected] : socketedCameraMap_)
	{
		for (auto const& [name, cameraFormLib] : cameraLib)
		{
			//ポインタの比較で分別する
			if (cameraConnected == cameraFormLib.get())
			{
				debugAgent.AddToHierarchyWindowAsActive<CameraBehavior>(name);
			}
			else
			{
				debugAgent.AddToHierarchyWindowAsInActive<CameraBehavior>(name);
			}
		}
	}
}

