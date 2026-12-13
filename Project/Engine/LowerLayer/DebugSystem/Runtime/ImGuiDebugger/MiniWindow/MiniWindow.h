#pragma once
#include "../ImGuiDebugger.h"
#include "ImGuiInterface.h"

class FrameButtons;

class DebugContext::ImGuiDebugger::MiniWindow
{
public:

	MiniWindow(NexusFieldProof proof_);
	~MiniWindow();

	void Show();

	//再生中か
	bool IsPlaying() const;
	//1フレーム進むボタンを押したかどうか
	bool ConsumeStepRequest();
	//リセットボタンを押したかどうか
	bool ConsumeResetRequest();

	//他クラスでミニウィンドウ設定の共有のため
	static inline char const* kWindowName = "##MiniWindow";
	static constexpr ImGuiInterface::WindowAttach kWindowAttach =
	ImGuiInterface::WindowAttach::kNoResize   | 
	ImGuiInterface::WindowAttach::kAutoResize | 
	ImGuiInterface::WindowAttach::kNoTitleBar | 
	ImGuiInterface::WindowAttach::kAutoResize;


private:

	std::unique_ptr<FrameButtons> frameButtons;

};

