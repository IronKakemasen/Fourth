#include "PreCompileHeader.h"
#include "WorkspaceWindow.h"
#include "ImGuiInterface.h"



//外部
#include "../../../../Math/Vector/Vector4.h"

using namespace ProjectConfig::Debug;


DebugContext::ImGuiDebugger::WorkspaceWindow::WorkspaceWindow(NexusFieldProof proof_)
{

}

void DebugContext::ImGuiDebugger::WorkspaceWindow::Show()
{
#ifndef NDEBUG

	//ウィンドウの位置とサイズを決定
	ImGuiInterface::SetNextWindowSize(ImGuiLayout::kWorkspaceWindowRateX, ImGuiLayout::kWorkspaceWindowRateY);
	ImGuiInterface::SetNextWindowPos(ImGuiLayout::kWorkspaceWindowPosX, ImGuiLayout::kWorkspaceWindowPosY);

	//最終描画結果をImGUiウィンドウで描画
	ImGuiInterface::Window window
	(
		kWindowName,
		ImGuiInterface::WindowAttach::kNoMove     |
		ImGuiInterface::WindowAttach::kNoCollapse |
		ImGuiInterface::WindowAttach::kNoResize
	);

	//こちら側で制御するタブの表示
	DefaultTabs();

#endif // !NDEBUG

}


void DebugContext::ImGuiDebugger::WorkspaceWindow::DefaultTabs()
{

	if (ImGuiInterface::BeginTabBarBool(kTabBarName))
	{
		ShowConsoleLog();

		if (ImGuiInterface::BeginTabItemBool("Frame"))
		{
			//フレーム時間の描画
			ImGuiInterface::EndTabItem();
		}
		ImGuiInterface::EndTabBar();
	}
}

void DebugContext::ImGuiDebugger::WorkspaceWindow::ShowConsoleLog()
{
	if (ImGuiInterface::BeginTabItemBool("ConsoleLog"))
	{
		auto const& consoleLogs = Logger::WatchConsoleLogTexts();

		//ログコンソールの描画
		ImGuiInterface::BeginChild("Log");

		for(auto const& log: consoleLogs)
		{
			ImGuiInterface::TextColored(log.second.c_str(), LogColorTable(log.first));
		}

		//スクロールの下端を見るように
		if (ImGuiInterface::IsScrollAtBottom())
		{
			ImGuiInterface::ScrollToBottom();
		}

		ImGuiInterface::EndChild();

		ImGuiInterface::EndTabItem();
	}

}

Vector4<float> const& DebugContext::ImGuiDebugger::WorkspaceWindow::LogColorTable(Logger::Priority priority_)
{
	static Vector4<float> colTable[(UINT)Logger::Priority::kCount]
	{
		MathConstants::kInv_255 * Vector4<float>{ 200,200,200,255 },
		MathConstants::kInv_255 * Vector4<float>{ 150,150,75,255 },
		MathConstants::kInv_255 * Vector4<float>{ 200,100,100,255 }
	};

	return colTable[(UINT)priority_];
}

