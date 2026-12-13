#include "PreCompileHeader.h"
#include "MiniWindow.h"


//外部
#include "../../../../../../External/AI/ImGui/FrameButtons.h"

using namespace ProjectConfig::Debug;

DebugContext::ImGuiDebugger::MiniWindow::MiniWindow(NexusFieldProof proof_)
{
	frameButtons = std::make_unique<FrameButtons>();
	Logger::Log("Instantiate: frameButtons", "MiniWindow.cpp");
}

DebugContext::ImGuiDebugger::MiniWindow::~MiniWindow()
{

}


bool DebugContext::ImGuiDebugger::MiniWindow::IsPlaying() const
{
	return frameButtons->IsPlaying();
}

bool DebugContext::ImGuiDebugger::MiniWindow::ConsumeStepRequest()
{
	return frameButtons->ConsumeStepRequest();
}

bool DebugContext::ImGuiDebugger::MiniWindow::ConsumeResetRequest()
{
	return frameButtons->ConsumeResetRequest();
}

void DebugContext::ImGuiDebugger::MiniWindow::Show()
{
#ifndef NDEBUG

    ImGuiInterface::Window window(kWindowName, kWindowAttach);

	frameButtons->Render();

#endif // !NDEBUG

}
