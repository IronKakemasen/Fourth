#pragma once
#include "HierarchyWindow.h"

class GameObjectContext;
class CameraContext;


struct DebugContext::ImGuiDebugger::HierarchyWindow::GameObjectContextProof
{
private:

	friend class GameObjectContext;
	explicit GameObjectContextProof() = default;
};

struct DebugContext::ImGuiDebugger::HierarchyWindow::CameraContextProof
{
private:

	friend class CameraContext;
	explicit CameraContextProof() = default;
};




