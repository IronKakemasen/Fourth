#include "SoundDebugger.h"



//外部
#include "../../../../../DebugSystem/Runtime/ImGuiDebugger/WorkspaceWindow/WorkspaceWindow.h"
#include "../../../../../DebugSystem/DebugContextDiplomats.h"


	//デバッグエージェントでヒエラルキーウィンドウにカメラの名前を登録する
//auto& debugAgent = debugContextDiplomat_.Access<DebugContext::ExecutionAgent>();

void AudioContext::Audio::SoundDebugger::WorkspaceWindow::ExpandToolsInWindow
(
	DebugContextDiplomat& debugContextDiplomat_
)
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

void AudioContext::Audio::SoundDebugger::WorkspaceWindow::NotifyFocusedName
(
	DebugContextDiplomat& debugContextDiplomat_,
	std::string const& name_
)
{
	//デバッグエージェントでワークスペースウィンドウに選択しているサウンド名を知らせる
	auto& debugAgent = debugContextDiplomat_.Access<DebugContext::ExecutionAgent>();

	debugAgent.FocusInWorkspaceWindow<SoundDataAI>(name_);
}

void AudioContext::Audio::SoundDebugger::WorkspaceWindow::ShowSelectableFiles(DebugContextDiplomat& debugContextDiplomat_)
{

}
