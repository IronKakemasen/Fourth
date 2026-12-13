#include "PreCompileHeader.h"
#include "FrameDebugger.h"





FrameContext::FrontlineSystems::FrameDebugger::FrameDebugger(NexusFieldProof proof_)
{

}

void FrameContext::FrontlineSystems::FrameDebugger::Update
(
	[[maybe_unused]] FrameRateScaler& frameRateScaler_,
	[[maybe_unused]] FrameController& frameController_,
	[[maybe_unused]] DebugContextDiplomat& debugContextDiplomat_
)
{
#ifndef NDEBUG

	//ミニウィンドウの反応をもとに、FPS制御を行う
	miniWindow.ManuplateFPS(frameRateScaler_, debugContextDiplomat_);

	//ワークスペースウィンドウにFPSモニタリングなどのツールを展開する
	workspaceWindow.ExpandDebugToolsInWorkspaceWindow(frameRateScaler_, frameController_);


#endif // !NDEBUG
}

