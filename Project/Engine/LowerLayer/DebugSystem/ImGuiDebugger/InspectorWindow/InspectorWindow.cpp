#include "PreCompileHeader.h"
#include "InspectorWindow.h"
#include "ImGuiInterface.h"

using namespace ProjectConfig::Debug;


DebugContext::ImGuiDebugger::InspectorWindow::InspectorWindow(NexusFieldProof proof_)
{

}


void DebugContext::ImGuiDebugger::InspectorWindow::Show
(
	[[maybe_unused]]std::pair<InspectorDealClasses, std::string const*> const& currentSelectTagName_
)
{
#ifndef NDEBUG

	curSelectTagName = currentSelectTagName_;

	//ウィンドウの位置とサイズを決定
	ImGuiInterface::SetNextWindowSize(ImGuiLayout::kInspectorWindowRateX, ImGuiLayout::kInspectorWindowRateY);
	ImGuiInterface::SetNextWindowPos(ImGuiLayout::kInspectorWindowPosX, ImGuiLayout::kInspectorWindowPosY);

	//最終描画結果をImGUiウィンドウで描画
	ImGuiInterface::Window window
	(
		kWindowName,
		ImGuiInterface::WindowAttach::kNoCollapse |
		ImGuiInterface::WindowAttach::kNoResize
	);

#endif

}
