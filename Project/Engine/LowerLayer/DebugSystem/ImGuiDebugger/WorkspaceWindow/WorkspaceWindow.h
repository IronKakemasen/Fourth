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

	//このクラスで制御する
	//ログコンソールの描画、フレーム時間の描画などを行う
	void DefaultTabs();
	void ShowConsoleLog();

	Vector4<float> const& LogColorTable(Logger::Priority priority_);

};

