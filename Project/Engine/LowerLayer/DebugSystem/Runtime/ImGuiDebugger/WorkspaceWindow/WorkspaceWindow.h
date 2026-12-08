#pragma once

#include "../ImGuiDebugger.h"
#include "../ImGuiInterface/ImGuiInterface.h"

template<typename T> struct Vector4;


class DebugContext::ImGuiDebugger::WorkspaceWindow
{
public:

	WorkspaceWindow(NexusFieldProof proof_);

	void Show();


	//書き込む先のウィンドウを共有するためにパブリック
	static inline char const* kWindowName = "--- Workspace ---";
	static inline char const* kTabBarName = "WorkspaceWindowTabBar";
    static constexpr ImGuiInterface::WindowAttach kWindowAttach = ImGuiInterface::WindowAttach::kNoCollapse | ImGuiInterface::WindowAttach::kNoResize | ImGuiInterface::WindowAttach::kNoMove;

private:

    struct FPSMonitor
    {
        void Show();
        void MeasureFPS();

        static constexpr UINT kHistorySize = 120;

        float history[kHistorySize] = {};
        int historyOffset{};

        float fps{};
        float updateTimer{};
        float averageFPS{};
        float minFPS{};

        std::vector<float> samples;
    };

    FPSMonitor fpsMonitor;

	//このクラスで制御するログコンソールの描画、フレーム時間の描画などを行う
	void DefaultTabs();
	void ShowConsoleLog();
	Vector4<float> const& LogColorTable(Logger::Priority priority_);

    //保存するコンソールログファイル名の記録用
    std::string consoleLogFileName{};

};

