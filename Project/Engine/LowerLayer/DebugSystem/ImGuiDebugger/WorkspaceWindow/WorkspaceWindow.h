#pragma once
#include "../ImGuiDebugger.h"

template<typename T> struct Vector4;


class DebugContext::ImGuiDebugger::WorkspaceWindow
{
public:

	WorkspaceWindow(NexusFieldProof proof_);

	void Show();


	//書き込む先のウィンドウを共有するためにパブリック
	static inline char const* kWindowName = "--- Workspace ---";
	static inline char const* kTabBarName = "WorkspaceWindowTabBar";

private:

    struct FPSMonitor
    {
        void Show();
        void MeasureFPS();

        static constexpr UINT kHistorySize= 120;

        float history[kHistorySize] = {};
        int historyOffset = 0;

        float fps{};
        float updateTimer = 0.0f;
        float averageFPS = 0.0f;
        float minFPS = 0.0f;
        float frameTime = 0.0f;

        std::vector<float> samples;
    };

    FPSMonitor fpsMonitor;

	//このクラスで制御する
	//ログコンソールの描画、フレーム時間の描画などを行う
	void DefaultTabs();
	void ShowConsoleLog();
	Vector4<float> const& LogColorTable(Logger::Priority priority_);

};

