#include "PreCompileHeader.h"
#include "InspectorWindow.h"

using namespace ProjectConfig::Debug;


DebugContext::ImGuiDebugger::InspectorWindow::InspectorWindow(NexusFieldProof proof_)
{

}


void DebugContext::ImGuiDebugger::InspectorWindow::Show
(
	[[maybe_unused]]std::pair<InspectorDealClasses, std::string> const& currentSelectTagName_
)
{
#ifndef NDEBUG


	curSelectTagName = currentSelectTagName_;

	//ウィンドウの位置とサイズを決定
	ImGuiInterface::SetNextWindowSize(ImGuiLayout::kInspectorWindowRateX, ImGuiLayout::kInspectorWindowRateY);
	ImGuiInterface::SetNextWindowPos(ImGuiLayout::kInspectorWindowPosX, ImGuiLayout::kInspectorWindowPosY);

	//最終描画結果をImGUiウィンドウで描画
	ImGuiInterface::Window window(kWindowName, kWindowAttach);

	if (curSelectTagName.second.size() > 0)
	{
		ImGuiInterface::Separator();
		ImGuiInterface::Text(NameTable(curSelectTagName.first));
		ImGuiInterface::Separator();
	}

#endif

}

char const* DebugContext::ImGuiDebugger::InspectorWindow::NameTable(InspectorDealClasses type_)const
{
	static char const* nameTable[(UINT)InspectorDealClasses::kCount] =
	{
		"< GameObject >",
		"< Camera >"
	};

	return nameTable[UINT(type_)];
}
