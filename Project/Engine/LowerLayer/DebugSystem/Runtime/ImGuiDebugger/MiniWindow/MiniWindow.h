#pragma once
#include "../ImGuiDebugger.h"


//外部
#include "../../../../../../External/AI/ImGui/FrameButtons.h"

class DebugContext::ImGuiDebugger::MiniWindow
{
public:

	MiniWindow(NexusFieldProof proof_);

	void Show();

	//再生中か
	bool IsPlaying() const;
	//1フレーム進むボタンを押したかどうか
	bool ConsumeStepRequest();
	//リセットボタンを押したかどうか
	bool ConsumeResetRequest();

private:

	FrameButtons frameButtons;
	static inline char const* kWindowName = "##MiniWindow";

};

