#include "CameraDebugger.h"
#include "../../CameraLibrary/CameraLibrary.h"


//外部
#include "ImGuiInterface.h"
#include "../../../../../../LowerLayer/DebugSystem/DebugContextDiplomats.h"


void CameraContext::FrontlineSystems::CameraController::CameraDebugger::HierarchyWindow::AddCameraNameToHierarchyWindow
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

