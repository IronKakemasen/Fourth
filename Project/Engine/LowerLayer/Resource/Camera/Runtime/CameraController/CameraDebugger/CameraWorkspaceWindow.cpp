#include "CameraDebugger.h"
#include "../../CameraLibrary/CameraLibrary.h"


//外部
#include "../../../../../../LowerLayer/DebugSystem/Runtime/ImGuiDebugger/WorkspaceWindow/WorkspaceWindow.h"

#include "../../../../../../../External/AI/ImGui/CameraNodeEditor.h"

CameraContext::FrontlineSystems::CameraController::CameraDebugger::WorkspaceWindow::WorkspaceWindow()
{
	cameraNodeEditor = std::make_unique<CameraNodeEditor>();
	Logger::Log("Instantiate: cameraNodeEditor ", "CameraWorkspaceWindow.cpp");
}

CameraContext::FrontlineSystems::CameraController::CameraDebugger::WorkspaceWindow::~WorkspaceWindow()
{

}


void CameraContext::FrontlineSystems::CameraController::CameraDebugger::WorkspaceWindow::ExpandDebugToolsInWindow
(
	std::unordered_map<StructuredBufferCameraData::SocketTag, CameraBehavior*>& socketedCameraMap_,
	CameraLibrary& cameraLibrary_
)
{
	ImGuiInterface::Window workspaceWindow
	(
		DebugContext::ImGuiDebugger::WorkspaceWindow::kWindowName,
		DebugContext::ImGuiDebugger::WorkspaceWindow::kWindowAttach
	);

	if (ImGuiInterface::BeginTabBarBool(DebugContext::ImGuiDebugger::WorkspaceWindow::kTabBarName))
	{
		if (ImGuiInterface::BeginTabItemBool("Camera"))
		{
			if (ImGuiInterface::BeginTabBarBool(DebugContext::ImGuiDebugger::WorkspaceWindow::kTabBarName))
			{
				if (ImGuiInterface::BeginTabItemBool("SocketEditor"))
				{
					//カメラ切り替え
					ChangeCamera(socketedCameraMap_, cameraLibrary_);

					ImGuiInterface::EndTabItem();
				}

				ImGuiInterface::EndTabBar();

			}

			ImGuiInterface::EndTabItem();

		}

		ImGuiInterface::EndTabBar();
	}

}

void CameraContext::FrontlineSystems::CameraController::CameraDebugger::WorkspaceWindow::ChangeCamera
(
	std::unordered_map<StructuredBufferCameraData::SocketTag, CameraBehavior*>& socketedCameraMap_,
	CameraLibrary& cameraLibrary_
)
{
#ifndef NDEBUG

	auto& cameraMap = cameraLibrary_.RefCameraLibrary();

	cameraNodeEditor->Draw(cameraMap, socketedCameraMap_);

#endif // !NDEBUG

}

