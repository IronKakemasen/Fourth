#pragma once
#include "../ImGuiDebugger.h"

class DebugContext::ImGuiDebugger::WorkspaceWindow
{
public:

	WorkspaceWindow(NexusFieldProof proof_);

	void Show();

private:

	static inline char const* kWindowName = "--- Workspace ---";


};

