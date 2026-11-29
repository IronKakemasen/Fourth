#pragma once
#include "../ImGuiDebugger.h"

class DebugContext::ImGuiDebugger::InspectorWindow
{
public:

	InspectorWindow(NexusFieldProof proof_);


	void Show(std::string const& selectedName_);

private:

	static inline char const* kWindowName = "---Inspector---";

};

