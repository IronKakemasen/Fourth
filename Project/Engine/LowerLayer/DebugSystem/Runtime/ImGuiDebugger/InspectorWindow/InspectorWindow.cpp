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

	if(currentSelectTagName_.second.size() > 0) curSelectTagName = currentSelectTagName_;

	//ウィンドウの位置とサイズを決定
	ImGuiInterface::SetNextWindowSize(ImGuiLayout::kInspectorWindowRateX, ImGuiLayout::kInspectorWindowRateY);
	ImGuiInterface::SetNextWindowPos(ImGuiLayout::kInspectorWindowPosX, ImGuiLayout::kInspectorWindowPosY);

	//最終描画結果をImGUiウィンドウで描画
	ImGuiInterface::Window window(kWindowName, kWindowAttach);

	if (curSelectTagName.second.size() > 0)
	{
		//リストの種類を表示
		ImGuiInterface::Separator();
		ImGuiInterface::Text(NameTable(curSelectTagName.first));
		ImGuiInterface::Separator();

		//フォーカスしているものの名前を表示
		std::string const nameCnv = "\"" + curSelectTagName.second + "\"";
		ImGuiInterface::TextColored(ImGuiInterface::Color<ImGuiInterface::kYellow>(), nameCnv.c_str());
	}

#endif

}

char const* DebugContext::ImGuiDebugger::InspectorWindow::NameTable(InspectorDealClasses type_)const
{
	static char const* nameTable[(UINT)InspectorDealClasses::kCount] =
	{
		"< GameObject >",
		"< Camera >",
		"< Model >",
		"< Light >",
		"< Sound >"
	};


	return nameTable[UINT(type_)];
}
