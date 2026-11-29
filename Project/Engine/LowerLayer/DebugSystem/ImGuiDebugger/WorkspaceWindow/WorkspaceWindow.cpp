#include "PreCompileHeader.h"
#include "WorkspaceWindow.h"
#include "ImGuiInterface.h"


using namespace ProjectConfig::Debug;


DebugContext::ImGuiDebugger::WorkspaceWindow::WorkspaceWindow(NexusFieldProof proof_)
{

}

void DebugContext::ImGuiDebugger::WorkspaceWindow::Show()
{
#ifndef NDEBUG

	//ウィンドウの位置とサイズを決定
	ImGuiInterface::SetNextWindowSize(ImGuiLayout::kWorkspaceWindowRateX, ImGuiLayout::kWorkspaceWindowRateY);
	ImGuiInterface::SetNextWindowPos(ImGuiLayout::kWorkspaceWindowPosX, ImGuiLayout::kWorkspaceWindowPosY);

	//最終描画結果をImGUiウィンドウで描画
	ImGuiInterface::Window window
	(
		kWindowName,
		ImGuiInterface::WindowAttach::kNoMove |
		ImGuiInterface::WindowAttach::kNoCollapse |
		ImGuiInterface::WindowAttach::kNoResize
	);

#endif // !NDEBUG

}
