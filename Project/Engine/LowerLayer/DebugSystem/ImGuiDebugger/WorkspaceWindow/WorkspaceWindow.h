#pragma once
#include "../ImGuiDebugger.h"

class DebugContext::ImGuiDebugger::WorkspaceWindow
{
public:

	WorkspaceWindow(NexusFieldProof proof_);

	void Show();


	//書き込む先のウィンドウを共有するためにパブリック
	static inline char const* kWindowName = "--- Workspace ---";

private:



};

