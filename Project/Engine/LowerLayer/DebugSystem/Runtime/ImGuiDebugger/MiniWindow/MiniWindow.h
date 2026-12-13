#pragma once
#include "../ImGuiDebugger.h"

class DebugContext::ImGuiDebugger::MiniWindow
{
public:

	MiniWindow(NexusFieldProof proof_);

	void Show();

private:

	static inline char const* kWindowName = "##MiniWindow";

};

