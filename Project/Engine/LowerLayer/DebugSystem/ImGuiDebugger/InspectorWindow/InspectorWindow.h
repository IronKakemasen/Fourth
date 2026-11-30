#pragma once
#include "../ImGuiDebugger.h"
#include "ImGuiInterface.h"

class DebugContext::ImGuiDebugger::InspectorWindow
{
public:

	InspectorWindow(NexusFieldProof proof_);


	void Show(std::pair<InspectorDealClasses, std::string const*> const& currentSelectTagName_);

	//他クラスでインスペクターウィンドウ設定の共有のため
	static inline char const* kWindowName = "--- Inspector ---";
	static constexpr ImGuiInterface::WindowAttach kWindowAttach = ImGuiInterface::WindowAttach::kNoCollapse | ImGuiInterface::WindowAttach::kNoResize | ImGuiInterface::WindowAttach::kNoMove;

private:

	char const* NameTable(InspectorDealClasses type_)const;

	std::pair<InspectorDealClasses, std::string const*> curSelectTagName;

};

