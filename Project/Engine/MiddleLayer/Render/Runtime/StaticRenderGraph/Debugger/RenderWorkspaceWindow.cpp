#include "RenderGraphDebugger.h"
#include "../RenderGraphExecutor/PathOperator/PathOperator.h"



#include "../../../../../LowerLayer/DebugSystem/Runtime/ImGuiDebugger/WorkspaceWindow/WorkspaceWindow.h"


using namespace RenderStateComponent;
using namespace ProjectConfig::Debug;
using namespace ProjectConfig;



void RenderContext::StaticRenderGraph::Debugger::WorkspaceWindow::ExpandToolsInWindow
(
	PathOperator& pathOperator_,
	RenderCmdWrapper& renderCmdWrapper_,
	BufferContextDiplomat& bufferContextDiplomat_,
	DebugContextDiplomat& debugContextDiplomat_
)
{
	ImGuiInterface::Window workspaceWindow
	(
		DebugContext::ImGuiDebugger::WorkspaceWindow::kWindowName,
		DebugContext::ImGuiDebugger::WorkspaceWindow::kWindowAttach
	);

	if (ImGuiInterface::BeginTabBarBool(DebugContext::ImGuiDebugger::WorkspaceWindow::kTabBarName))
	{
		if (ImGuiInterface::BeginTabItemBool("Render"))
		{
			if (ImGuiInterface::BeginTabBarBool(DebugContext::ImGuiDebugger::WorkspaceWindow::kTabBarName))
			{
				if (ImGuiInterface::BeginTabItemBool("RenderTargets"))
				{
					//各パスの描画結果一覧を表示して、選択する
					ShowRenderTargetsThumbnail
					(
						pathOperator_,
						renderCmdWrapper_,
						bufferContextDiplomat_,
						debugContextDiplomat_
					);

					ImGuiInterface::EndTabItem();
				}

				if (ImGuiInterface::BeginTabItemBool("Settings"))
				{
					//描画設定の変更
					ChangeRenderingSettings(pathOperator_);

					ImGuiInterface::EndTabItem();
				}

				ImGuiInterface::EndTabBar();

			}

			ImGuiInterface::EndTabItem();

		}

		ImGuiInterface::EndTabBar();
	}

	ShowAnotherViewWindow();

}

void RenderContext::StaticRenderGraph::Debugger::WorkspaceWindow::ShowAnotherViewWindow()
{

#ifndef NDEBUG

	static float const imageWidth = ImGuiLayout::kAnotherViewImageRateX * (float)Window::Width();
	static float const imageHeight = ImGuiLayout::kAnotherViewImageRateY * (float)Window::Height();

	//選択しているバッファのビューをテクスチャとしてウィンドウに描画
	for (UINT i{};i < kNumAnotherViewWindowLimit;++i)
	{
		if (selectedHandleCacheArr[i].first.empty()) continue;
 
		std::string windowName =
			"View[" + std::to_string(i) + "]: " + selectedHandleCacheArr[i].first;

		ImGuiInterface::SetNextWindowSize(ImGuiLayout::kAnotherViewWindowRateX, ImGuiLayout::kAnotherViewWindowRateY);

		ImGuiInterface::Window window
		(
			windowName.c_str(),
			ImGuiInterface::WindowAttach::kNoResize|
			ImGuiInterface::WindowAttach::kNoScrollbar,
			&passNamesActiveFlagMap[selectedHandleCacheArr[i].first]
		);

		ImGuiInterface::AlwaysFocus();

		//最終描画結果をImGUiウィンドウで描画
		ImGuiInterface::Image
		(
			selectedHandleCacheArr[i].second,
			imageWidth,
			imageHeight
		);

	}

	//passNamesActiveFlagMapのファルスフラグが立っているやつの名前と
	//selectedHandleCacheArrの名前が一致していたらそいつの名前を空にする
	UINT cnt{};
	for (auto const& [name, flag] : passNamesActiveFlagMap)
	{
		if (!flag)
		{
			for (UINT i{};i < kNumAnotherViewWindowLimit;++i)
			{
				if (name == selectedHandleCacheArr[i].first)
				{
					selectedHandleCacheArr[i].first.clear();
					cnt++;
					break;
				}
			}
		}

		if (cnt >= kNumAnotherViewWindowLimit) break;
	}

#endif // !NDEBUG

}


void RenderContext::StaticRenderGraph::Debugger::WorkspaceWindow::ShowRenderTargetsThumbnail
(
	PathOperator& pathOperator_,
	RenderCmdWrapper& renderCmdWrapper_,
	BufferContextDiplomat& bufferContextDiplomat_,
	DebugContextDiplomat& debugContextDiplomat_
)
{
	SetRenderingHandle
	(
		pathOperator_.RunPathDebug(bufferContextDiplomat_, renderCmdWrapper_)
	);
}

void RenderContext::StaticRenderGraph::Debugger::WorkspaceWindow::ChangeRenderingSettings(PathOperator& pathOperator_)
{

	ImGuiInterface::TextDisabled("FillMode: ");
	ImGuiInterface::SameLine();

	for (UINT i{};i < (UINT)FillMode::kCount;++i)
	{
		if
		(
			ImGuiInterface::RadioButtonBool
			(
				FillModeToString(FillMode(i)).c_str(),
				(UINT)curDebugFillMode,
				i
			)
		)
		{
			curDebugFillMode = FillMode(i);
		}

		if(i == 0) ImGuiInterface::SameLine();
	}

	pathOperator_.ChangeDebugFillMode(curDebugFillMode);

}

void RenderContext::StaticRenderGraph::Debugger::WorkspaceWindow::SetRenderingHandle
(
	std::pair<std::string, D3D12_GPU_DESCRIPTOR_HANDLE> const& src_
)
{
	//選択していなかったならリターン
	if (src_.first.empty()) return;

	if (IsShowing(src_.first)) return;

	//選択したビューを既に表示しているならリターン
	for (UINT i{};i < kNumAnotherViewWindowLimit;++i)
	{
		if (selectedHandleCacheArr[i].first == src_.first) return;
	}

	//空いているウィンドウがあればそこにセットする
	for (UINT i{};i < kNumAnotherViewWindowLimit;++i)
	{
		if (selectedHandleCacheArr[i].first.empty())
		{
			Select(src_, i);
			selectedHandleCacheArr[i].second = src_.second;

			return;
		}
	}

	//ウィンドウが空いていなくて、新参者が来たらけつ番目のウィンドウに入れる
	Select(src_, kNumAnotherViewWindowLimit - 1);

}

bool RenderContext::StaticRenderGraph::Debugger::WorkspaceWindow::IsShowing(std::string const& passName_)
{
	for (UINT i{};i < kNumAnotherViewWindowLimit;++i)
	{
		if (selectedHandleCacheArr[i].first == passName_) return true;
	}

	return false;
}

void RenderContext::StaticRenderGraph::Debugger::WorkspaceWindow::Select
(
	std::pair<std::string, D3D12_GPU_DESCRIPTOR_HANDLE> const& src_, 
	UINT index_
)
{
	selectedHandleCacheArr[index_] = src_;

	auto it = passNamesActiveFlagMap.find(src_.first);
	if (it == passNamesActiveFlagMap.end())
	{
		passNamesActiveFlagMap[src_.first];
	}

	passNamesActiveFlagMap[src_.first] = true;
}
