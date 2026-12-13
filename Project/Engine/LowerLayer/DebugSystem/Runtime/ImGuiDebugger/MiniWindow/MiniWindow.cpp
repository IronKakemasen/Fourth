#include "PreCompileHeader.h"
#include "MiniWindow.h"

#include "../../../../../../External/AI/ImGui/FrameButtons.h"


DebugContext::ImGuiDebugger::MiniWindow::MiniWindow(NexusFieldProof proof_)
{

}


void DebugContext::ImGuiDebugger::MiniWindow::Show()
{
	static FrameButtons frameButtons;

	frameButtons.Render();

	if (frameButtons.IsPlaying())
	{
		
	}

}
