#pragma once

#include "../ImGuiDebugger.h"
#include "../ImGuiInterface/ImGuiInterface.h"


struct SoundDataAI;

//ワークスペースウィンドウでフォーカスしてインスペクターウィンドウに表示できるクラスのコンセプト
template<typename T>
concept FocusableClass =
std::same_as<T, SoundDataAI>;


class DebugContext::ImGuiDebugger::WorkspaceWindow
{
public:

	WorkspaceWindow(NexusFieldProof proof_);

	void Show();

	template<FocusableClass T>
	void Focus(std::string const& name_)
	{
		focusedTagName = std::make_pair(DealClassTraits<T>::kTag, name_);
	}

	//現在フォーカスしている者の情報をパスする。呼び終わったら中身はクリアされる
	std::pair<DebugContext::ImGuiDebugger::WorkspaceDealClasses, std::string> PassFocuedTagName();

	//書き込む先のウィンドウを共有するためにパブリック
	static inline char const* kWindowName = "--- Workspace ---";
	static inline char const* kTabBarName = "WorkspaceWindowTabBar";
    static constexpr ImGuiInterface::WindowAttach kWindowAttach = ImGuiInterface::WindowAttach::kNoCollapse | ImGuiInterface::WindowAttach::kNoResize | ImGuiInterface::WindowAttach::kNoMove;

private:

	//扱えるクラスとタグを結び付ける
	template<typename DealClass>
	struct DealClassTraits;

	//このクラスで制御するログコンソールの描画を行う
	void DefaultTabs();
	void ShowConsoleLog();
	Vector4<float> const& LogColorTable(Logger::Priority priority_);

    //保存するコンソールログファイル名の記録用
    std::string consoleLogFileName{};
	//ワークスペースウィンドウで選択したものの名前を保管して、インスペクターウィンドウへ渡す
	std::pair<WorkspaceDealClasses, std::string> focusedTagName;

};


template<>
struct DebugContext::ImGuiDebugger::WorkspaceWindow::DealClassTraits<SoundDataAI>
{
	static constexpr WorkspaceDealClasses kTag = WorkspaceDealClasses::kSound;
};
