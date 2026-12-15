#include "SoundDebugger.h"



//外部
#include "../../../../../DebugSystem/Runtime/ImGuiDebugger/WorkspaceWindow/WorkspaceWindow.h"

void AudioContext::Audio::SoundDebugger::WorkspaceWindow::ExpandToolsInWindow()
{
	ImGuiInterface::Window workspaceWindow
	(
		DebugContext::ImGuiDebugger::WorkspaceWindow::kWindowName,
		DebugContext::ImGuiDebugger::WorkspaceWindow::kWindowAttach
	);

	if (ImGuiInterface::BeginTabBarBool(DebugContext::ImGuiDebugger::WorkspaceWindow::kTabBarName))
	{
		if (ImGuiInterface::BeginTabItemBool("Sound"))
		{


			ImGuiInterface::EndTabItem();
		}

		ImGuiInterface::EndTabBar();
	}


}
