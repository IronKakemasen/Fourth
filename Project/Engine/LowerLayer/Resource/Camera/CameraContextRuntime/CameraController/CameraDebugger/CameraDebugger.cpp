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
	auto const& currentFocusedNameTag =
		debugAgent.WatchCurrentFocusedNameTag(DebugContext::ExecutionAgent::InspectorWindowWriterLicence{});

	//そもそもゲームオブジェクトをフォーカスしていないなかったり、
	//名前入ってなかったらリターン
	if
	(
		currentFocusedNameTag.first != DebugContext::ImGuiDebugger::InspectorDealClasses::kCamera ||
		currentFocusedNameTag.second.size() == 0
	)
	{
		focusedCameraName.clear();
		focusedSockedName.clear();
		focusedCamera = nullptr;
		return;
	}

	//検索して名前がヒットしなくてもリターン
	FindFocusedCamera(cameraLibrary_, socketedCameraMap_,currentFocusedNameTag.second);
	if (!focusedCamera) return;

	ImGuiInterface::Window inspectorWindow
	(
		DebugContext::ImGuiDebugger::InspectorWindow::kWindowName,
		DebugContext::ImGuiDebugger::InspectorWindow::kWindowAttach
	);


	//共通のカメラのデバッグ表示
	CommonDebug();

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


void CameraContext::FrontlineSystems::CameraController::CameraDebugger::CommonDebug()
{

	//接続されているソケット名を表示
	ImGuiInterface::Text(focusedSockedName.c_str());
	
	//カメラ専用のトランスフォームのデバッグ表示
	focusedCamera->DebugCameraTransform();

}


void CameraContext::FrontlineSystems::CameraController::CameraDebugger::FindFocusedCamera
(
	CameraLibrary& cameraLibrary_, 
	std::unordered_map<StructuredBufferCameraData::SocketTag, CameraBehavior*>& socketedCameraMap_,
	std::string const& dstName_
)
{
	//カメラ名のキャッシュが空だったり、別のカメラ名が引数に来た時に検索する
	if (focusedCameraName.size() == 0 || focusedCameraName != dstName_)
	{
		focusedCamera = cameraLibrary_.Export(dstName_);
		if (!focusedCamera) return;

		//対象のカメラがどこのソケットに接続されているか検索する
		auto const& cameraLib = cameraLibrary_.RefCameraLibrary();
		for (auto& [socketType, cameraConnected] : socketedCameraMap_)
		{
			if (cameraConnected == focusedCamera)
			{
				focusedSockedName = "Socket Type: " + StructuredBufferCameraData::SocketName(socketType);
				break;
			}
		}

	}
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

