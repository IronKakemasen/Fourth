#include "PreCompileHeader.h"
#include "InputMappingManager.h"


//外部
#include "../../../../../DebugSystem/Runtime/ImGuiDebugger/WorkspaceWindow/WorkspaceWindow.h"

InputContext::FrontlineSystems::InputMappingManager::InputMappingManager(NexusFieldProof proof_)
{

}

void InputContext::FrontlineSystems::InputMappingManager::Update(MappedInput& mappedInput_)
{

#ifndef NDEBUG

	ImGuiInterface::Window workspaceWindow
	(
		DebugContext::ImGuiDebugger::WorkspaceWindow::kWindowName,
		DebugContext::ImGuiDebugger::WorkspaceWindow::kWindowAttach
	);

	if (ImGuiInterface::BeginTabBarBool(DebugContext::ImGuiDebugger::WorkspaceWindow::kTabBarName))
	{
		if (ImGuiInterface::BeginTabItemBool("Input"))
		{
			//入力マッピングツール
			InputMappingEditor(mappedInput_);


			ImGuiInterface::EndTabItem();

		}

		ImGuiInterface::EndTabBar();
	}

#endif

}

void InputContext::FrontlineSystems::InputMappingManager::InputMappingEditor(MappedInput& mappedInput_)
{


}

