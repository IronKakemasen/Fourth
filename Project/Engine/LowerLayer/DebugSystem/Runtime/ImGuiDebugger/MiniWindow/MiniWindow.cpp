#include "PreCompileHeader.h"
#include "MiniWindow.h"


DebugContext::ImGuiDebugger::MiniWindow::MiniWindow(NexusFieldProof proof_)
{

}

bool DebugContext::ImGuiDebugger::MiniWindow::IsPlaying() const
{
	return frameButtons.IsPlaying();
}

bool DebugContext::ImGuiDebugger::MiniWindow::ConsumeStepRequest()
{
	return frameButtons.ConsumeStepRequest();
}

bool DebugContext::ImGuiDebugger::MiniWindow::ConsumeResetRequest()
{
	return frameButtons.ConsumeResetRequest();
}

void DebugContext::ImGuiDebugger::MiniWindow::Show()
{
#ifndef NDEBUG

	frameButtons.Render();

#endif // !NDEBUG

}
