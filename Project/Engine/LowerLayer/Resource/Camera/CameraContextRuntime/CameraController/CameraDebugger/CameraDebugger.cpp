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
	[[maybe_unused]]std::unordered_map<StructuredBufferCameraData::SocketTag, CameraBehavior*>& socketedCameraMap_,
	[[maybe_unused]]CameraLibrary& cameraLibrary_,
	[[maybe_unused]]SceneDebugInterface& debugInterface_,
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
		debugInterface_,
		debugContextDiplomat_
	);

#endif

}

void CameraContext::FrontlineSystems::CameraController::CameraDebugger::ShowCameraInfoInInspector
(
	std::unordered_map<StructuredBufferCameraData::SocketTag, CameraBehavior*>& socketedCameraMap_,
	CameraLibrary& cameraLibrary_,
	SceneDebugInterface& debugInterface_,
	DebugContextDiplomat& debugContextDiplomat_
)
{

	//デバッグエージェントから現在、ヒエラルキーウィンドウでフォーカスしている名前を教えてもらう
	auto& debugAgent = debugContextDiplomat_.Access<DebugContext::ExecutionAgent>();
	auto const& currentFocusedName = debugAgent.WatchCurrentFocusedName<CameraBehavior>
		(DebugContext::ExecutionAgent::InspectorWindowWriterLicence{});

	//名前入ってなかったらリターン
	if(currentFocusedName.size() == 0)
	{
		focusedCameraName.clear();
		focusedCamera = nullptr;
		return;
	}

	//検索して名前がヒットしなくてもリターン
	FindFocusedCamera(cameraLibrary_, currentFocusedName);
	if (!focusedCamera) return;

	ImGuiInterface::Window inspectorWindow
	(
		DebugContext::ImGuiDebugger::InspectorWindow::kWindowName,
		DebugContext::ImGuiDebugger::InspectorWindow::kWindowAttach
	);


	//共通のカメラのデバッグ表示
	CommonDebug(socketedCameraMap_);

	//継承先カメラ固有のデバッグ表示
	UniqueDebug(debugInterface_);

}

void CameraContext::FrontlineSystems::CameraController::CameraDebugger::UniqueDebug
(
	SceneDebugInterface& debugInterface_
)
{
	if (ImGuiInterface::TreeNodeBool("Unique"))
	{
		focusedCamera->Debug(debugInterface_);

		ImGuiInterface::TreePop();
	}
}


void CameraContext::FrontlineSystems::CameraController::CameraDebugger::CommonDebug
(std::unordered_map<StructuredBufferCameraData::SocketTag, CameraBehavior*>& socketedCameraMap_)
{

	//接続されているソケット名を表示
	ImGuiInterface::TextColored(ImGuiInterface::Color<ImGuiInterface::kGreen>(), GetSocketName(socketedCameraMap_).c_str());
	
	//カメラ専用のトランスフォームのデバッグ表示
	focusedCamera->DebugCameraTransform();

}


void CameraContext::FrontlineSystems::CameraController::CameraDebugger::FindFocusedCamera
(
	CameraLibrary& cameraLibrary_, 
	std::string const& dstName_
)
{
	//カメラ名のキャッシュが空だったり、別のカメラ名が引数に来た時に検索する
	if (focusedCameraName.size() == 0 || focusedCameraName != dstName_)
	{
		focusedCameraName = dstName_;

		focusedCamera = cameraLibrary_.Export(dstName_);
		if (!focusedCamera) return;
	}
}

std::string CameraContext::FrontlineSystems::CameraController::CameraDebugger::GetSocketName
(std::unordered_map<StructuredBufferCameraData::SocketTag, CameraBehavior*>& socketedCameraMap_)
{
	//対象のカメラがどこのソケットに接続されているか検索する
	std::string socketName = "";
	for (auto& [socketType, cameraConnected] : socketedCameraMap_)
	{
		if (cameraConnected == focusedCamera)
		{
			socketName = "Socket Type: " + StructuredBufferCameraData::SocketName(socketType);
			break;
		}
	}

	if (socketName.size() == 0)
	{
		socketName += "Socket Type: kNone" ;
	}

	return socketName;
}


void CameraContext::FrontlineSystems::CameraController::CameraDebugger::AddCameraNameToHierarchyWindow
(
	std::unordered_map<StructuredBufferCameraData::SocketTag, CameraBehavior*>& socketedCameraMap_,
	CameraLibrary& cameraLibrary_,
	DebugContextDiplomat& debugContextDiplomat_
)
{
	//デバッグエージェントでヒエラルキーウィンドウにカメラの名前を登録する
	auto& debugAgent = debugContextDiplomat_.Access<DebugContext::ExecutionAgent>();

	//更新する必要があるカメラ(描画のために使用しているカメラ)の更新処理を呼ぶ
	//ソケットに接続されているカメラはアクティブ、そうでないのが非アクティブ
	auto const& cameraLib = cameraLibrary_.RefCameraLibrary();
	for (auto const& [name, cameraFormLib] : cameraLib)
	{
		bool isActive{};

		for (auto& [socketType, cameraConnected] : socketedCameraMap_)
		{
			//ポインタの比較で分別する
			if (cameraConnected == cameraFormLib.get())
			{
				isActive = true;
				break;
			}
		}

		if (isActive) debugAgent.AddToHierarchyWindowAsActive<CameraBehavior>(name);
		else debugAgent.AddToHierarchyWindowAsInActive<CameraBehavior>(name);
		
	}

}

