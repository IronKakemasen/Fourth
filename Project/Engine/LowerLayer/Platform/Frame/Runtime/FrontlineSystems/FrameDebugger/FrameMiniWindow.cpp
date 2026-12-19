#include "FrameDebugger.h"
#include "../FrameRateScaler/FrameRateScaler.h"


//外部
#include "../../../../../DebugSystem/DebugContextDiplomats.h"
//外部
#include "../../../../../DebugSystem/Runtime/ImGuiDebugger/MiniWindow/MiniWindow.h"


void FrameContext::FrontlineSystems::FrameDebugger::MiniWindow::ManuplateFPS
(
	FrameRateScaler& frameRateScaler_,
	DebugContextDiplomat& debugContextDiplomat_
)
{
	auto& debugAgent = debugContextDiplomat_.Access<DebugContext::ExecutionAgent>();
	DebugContext::ExecutionAgent::RelatedMiniWindowProof proof;

	//ミニウィンドウを開く
	ImGuiInterface::Window window
	(
		DebugContext::ImGuiDebugger::MiniWindow::kWindowName,
		DebugContext::ImGuiDebugger::MiniWindow::kWindowAttach
	);

	//再生・ストップを同期させる
	if (debugAgent.IsPlaying(proof))
	{
		frameRateScaler_.ToggleStatus<FrameContext::FrontlineSystems::Status::kResume>();
	}
	else
	{
		frameRateScaler_.ToggleStatus<FrameContext::FrontlineSystems::Status::kPause>();

		//ポーズ中にコマ送りボタンが押されたらそれも同期
		if (debugAgent.ConsumeStepRequest(proof))
		{
			frameRateScaler_.Step();
		}
	}

	frameRateScaler_.Debug();

}

