#include "PreCompileHeader.h"
#include "SceneViewWindow.h"
#include "../ImGuiInterface/ImGuiInterface.h"


using namespace ProjectConfig;
using namespace ProjectConfig::Debug;

DebugContext::ImGuiDebugger::SceneViewWindow::SceneViewWindow(NexusFieldProof proof_)
{

}


void DebugContext::ImGuiDebugger::SceneViewWindow::Show(D3D12_GPU_DESCRIPTOR_HANDLE finalColorBufferGpuHandle_)
{
#ifndef NDEBUG

	static float const imageWidth = ImGuiLayout::kSceneViewImageRateX * (float)Window::Width();
	static float const imageHeight = ImGuiLayout::kSceneViewImageRateY * (float)Window::Height();

	//ウィンドウの位置とサイズを決定
	ImGuiInterface::SetNextWindowSize(ImGuiLayout::kSceneViewWindowRateX, ImGuiLayout::kSceneViewWindowRateY);
	ImGuiInterface::SetNextWindowPos(ImGuiLayout::kSceneViewWindowPosX, ImGuiLayout::kSceneViewWindowPosY);

	//最終描画結果をImGUiウィンドウで描画
	ImGuiInterface::Window window
	(
		kWindowName,
		ImGuiInterface::WindowAttach::kNoMove     |
		ImGuiInterface::WindowAttach::kNoCollapse |
		ImGuiInterface::WindowAttach::kNoResize
	);

	ImGuiInterface::Image(finalColorBufferGpuHandle_, imageWidth, imageHeight);

#endif // !NDEBUG

}



