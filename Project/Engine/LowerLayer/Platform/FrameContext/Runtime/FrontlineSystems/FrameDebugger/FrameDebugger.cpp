#include "PreCompileHeader.h"
#include "FrameDebugger.h"
#include "../../FrameController/FrameController.h"


//外部
#include "../../../../../../LowerLayer/DebugSystem/Runtime/ImGuiDebugger/WorkspaceWindow/WorkspaceWindow.h"


FrameContext::FrontlineSystems::FrameDebugger::FrameDebugger(NexusFieldProof proof_)
{

}

void FrameContext::FrontlineSystems::FrameDebugger::Update
(
	[[maybe_unused]] FrameRateScaler& frameRateScaler_,
	[[maybe_unused]] FrameController& frameController_
)
{
#ifndef NDEBUG

	//フレームの計測を行う
	fpsMonitor.Measure(frameController_.WatchRawDeltaTime());

	ExpandDebugToolsInWorkspaceWindow(frameRateScaler_, frameController_);

#endif // !NDEBUG
}
void FrameContext::FrontlineSystems::FrameDebugger::ExpandDebugToolsInWorkspaceWindow
(
	FrameRateScaler& frameRateScaler_,
	FrameController& frameController_
)
{

	ImGuiInterface::Window workspaceWindow
	(
		DebugContext::ImGuiDebugger::WorkspaceWindow::kWindowName,
		DebugContext::ImGuiDebugger::WorkspaceWindow::kWindowAttach
	);

	if (ImGuiInterface::BeginTabBarBool(DebugContext::ImGuiDebugger::WorkspaceWindow::kTabBarName))
	{
		if (ImGuiInterface::BeginTabItemBool("Frame"))
		{
			if (ImGuiInterface::BeginTabBarBool(DebugContext::ImGuiDebugger::WorkspaceWindow::kTabBarName))
			{
				if (ImGuiInterface::BeginTabItemBool("Performance"))
				{
					//フレーム時間の描画
					fpsMonitor.Show();
					ImGuiInterface::EndTabItem();


				}

				ImGuiInterface::EndTabBar();
			}

			ImGuiInterface::EndTabItem();
		}

		ImGuiInterface::EndTabBar();
	}
}
void FrameContext::FrontlineSystems::FrameDebugger::FPSMonitor::Measure(float deltaTime_)
{
	//最初のフレームはスキップする
	if (isFirstFrame)
	{
		isFirstFrame = false;
		return;
	}

	//０割になるのでリターン
	if (deltaTime_ == 0.0f) return;

	fps = 1.0f / deltaTime_;

	history[historyOffset] = fps;
	historyOffset = (historyOffset + 1) % kHistorySize;
	updateTimer += deltaTime_;
	samples.push_back(fps);

	if (updateTimer >= 1.0f)
	{
		if (!samples.empty())
		{
			averageFPS = std::accumulate
			(
				samples.begin(),
				samples.end(),
				0.0f
			) / samples.size();

			minFPS = *std::min_element
			(
				samples.begin(),
				samples.end()
			);
		}

		samples.clear();
		updateTimer = 0.0f;
	}
}
void FrameContext::FrontlineSystems::FrameDebugger::FPSMonitor::Show()
{
	ImGuiInterface::BeginColumns(nullptr, 3, false);
	
	//現在FPS 
	ImGuiInterface::TextDisabled("Current");
	ImGuiInterface::TextColoredFormatable
	(
		ImGuiInterface::Color<ImGuiInterface::FavoriteColor::kGreen>(),
		"%.1f FPS",
		fps
	);

	ImGuiInterface::NextColumn();
	
	ImGuiInterface::TextDisabled("Average");
	ImGuiInterface::TextColoredFormatable
	(
		ImGuiInterface::Color<ImGuiInterface::FavoriteColor::kWhite>(),
		"%.1f",
		averageFPS
	);

	ImGuiInterface::NextColumn();
	
	ImGuiInterface::TextDisabled("Min");
	ImGuiInterface::TextColoredFormatable
	(
		ImGuiInterface::Color<ImGuiInterface::FavoriteColor::kRed>(),
		"%.1f",
		minFPS
	);

	ImGuiInterface::EndColumns();
	
	//グラフ
	ImGuiInterface::PlotLines
	(
		"##fpsGraph",
		history,
		kHistorySize,
		historyOffset,
		nullptr,
		0.0f,
		240.0f,
		-1.0f,
		85.0f
	);
}