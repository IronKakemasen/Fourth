#pragma once
#include "HierarchyWindow.h"

class GameObjectContext;

struct DebugContext::ImGuiDebugger::HierarchyWindow::GameObjectContextProof
{
private:

	friend class GameObjectContext;
	explicit GameObjectContextProof() = default;
};



