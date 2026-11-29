#pragma once
#include "../ImGuiDebugger.h"

class DebugContext::ImGuiDebugger::InspectorWindow
{
public:

	InspectorWindow(NexusFieldProof proof_);


	void Show(std::pair<InspectorDealClasses, std::string const*> const& currentSelectTagName_);

private:

	static inline char const* kWindowName = "--- Inspector ---";
	std::pair<InspectorDealClasses, std::string const*> curSelectTagName;

};

