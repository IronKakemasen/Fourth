#include "PreCompileHeader.h"
#include "WorkspaceWindow.h"



//外部
#include "../../../../../Math/Vector/Vector4.h"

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

std::pair<DebugContext::ImGuiDebugger::WorkspaceDealClasses, std::string>
DebugContext::ImGuiDebugger::WorkspaceWindow::PassFocuedTagName()
{
    std::pair<DebugContext::ImGuiDebugger::WorkspaceDealClasses, std::string> tmp;

    if (!focusedTagName.second.empty()) 
    {
        tmp = focusedTagName;
        //毎フレームフォーカスせんように
        focusedTagName.second.clear();
    }
    return tmp;
}


void DebugContext::ImGuiDebugger::WorkspaceWindow::DefaultTabs()
{

    if (ImGuiInterface::BeginTabBarBool(kTabBarName))
    {
        if (ImGuiInterface::BeginTabItemBool("Log"))
        {
            ShowConsoleLog();

            ImGuiInterface::EndTabItem();

        }

        ImGuiInterface::EndTabBar();
    }
}

void DebugContext::ImGuiDebugger::WorkspaceWindow::ShowConsoleLog()
{
    //クリアボタン
    if (ImGuiInterface::Button("Clear"))
    {
        Logger::ClearConsoleLog();
    }

    ImGuiInterface::SameLine();

    //ファイル書き込みボタン
    if (ImGuiInterface::Button("Output"))
    {
        Logger::ConsoleLog<Logger::kSystemLike>("Console Log File has Outputted( " + consoleLogFileName + " )");
        Logger::OutputConsoleLog(consoleLogFileName);
    }

    ImGuiInterface::SameLine();
    ImGuiInterface::TextDisabled("File Name: ");
    ImGuiInterface::SameLine();
    ImGuiInterface::InputText("##File Name", consoleLogFileName);


    auto const& consoleLogs = Logger::WatchConsoleLogTexts();

    //ログコンソールの描画
    ImGuiInterface::BeginChild("Log");

    for (auto const& log : consoleLogs)
    {
        ImGuiInterface::TextColored(LogColorTable(log.first), log.second.c_str());
    }

    //スクロールの下端を見るように
    if (ImGuiInterface::IsScrollAtBottom())
    {
        ImGuiInterface::ScrollToBottom();
    }

    ImGuiInterface::EndChild();


}


Vector4<float> const& DebugContext::ImGuiDebugger::WorkspaceWindow::LogColorTable(Logger::Priority priority_)
{
    static Vector4<float> colTable[(UINT)Logger::Priority::kCount]
    {
        ImGuiInterface::Color<ImGuiInterface::FavoriteColor::kGreen>(),
        ImGuiInterface::Color<ImGuiInterface::FavoriteColor::kYellow>(),
        ImGuiInterface::Color<ImGuiInterface::FavoriteColor::kRed>(),
        ImGuiInterface::Color<ImGuiInterface::FavoriteColor::kGray>()
    };

    return colTable[(UINT)priority_];
}

