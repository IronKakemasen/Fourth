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
        ImGuiInterface::WindowAttach::kNoMove |
        ImGuiInterface::WindowAttach::kNoCollapse |
        ImGuiInterface::WindowAttach::kNoResize
    );

    //フレームの計測を行う
    fpsMonitor.MeasureFPS();

    //こちら側で制御するタブの表示
    DefaultTabs();

#endif // !NDEBUG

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

        if (ImGuiInterface::BeginTabItemBool("Performance"))
        {
            //フレーム時間の描画
            fpsMonitor.Show();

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

void DebugContext::ImGuiDebugger::WorkspaceWindow::FPSMonitor::MeasureFPS()
{
    float dt = ImGuiInterface::GetDeltaTime();
    if (dt == 0.0f) return;

    fps = 1.0f / dt;

    history[historyOffset] = fps;
    historyOffset = (historyOffset + 1) % kHistorySize;

    updateTimer += dt;

    samples.push_back(fps);

    if (updateTimer >= 1.0f)
    {
        if (!samples.empty())
        {
            averageFPS = std::accumulate
            (
                samples.begin(),
                samples.end(),
                0.0f
            ) / samples.size();

            minFPS = *std::min_element
            (
                samples.begin(),
                samples.end()
            );
        }

        samples.clear();
        updateTimer = 0.0f;
    }

}

void DebugContext::ImGuiDebugger::WorkspaceWindow::FPSMonitor::Show()
{
    ImGuiInterface::BeginColumns(nullptr, 3, false);


    //現在FPS 
    ImGuiInterface::TextDisabled("Current");
    ImGuiInterface::TextColoredFormatable
    (
        ImGuiInterface::Color<ImGuiInterface::FavoriteColor::kGreen>(),
        "%.1f FPS",
        fps
    );

    ImGuiInterface::NextColumn();

    ImGuiInterface::TextDisabled("Average");

    ImGuiInterface::TextColoredFormatable
    (
        ImGuiInterface::Color<ImGuiInterface::FavoriteColor::kWhite>(),
        "%.1f",
        averageFPS
    );

    ImGuiInterface::NextColumn();

    ImGuiInterface::TextDisabled("Min");

    ImGuiInterface::TextColoredFormatable
    (
        ImGuiInterface::Color<ImGuiInterface::FavoriteColor::kRed>(),
        "%.1f",
        minFPS
    );


    ImGuiInterface::EndColumns();

    //グラフ
    ImGuiInterface::PlotLines
    (
        "##fpsGraph",
        history,
        kHistorySize,
        historyOffset,
        nullptr,
        0.0f,
        240.0f,
        -1.0f,
        85.0f
    );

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

