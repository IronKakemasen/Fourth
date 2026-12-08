#include "PreCompileHeader.h"
#include "ImGuiSetUpper.h"
#include "../ImGuiInclude.h"


//外部
#include "../../../Core/Window/Diplomat/WindowContextDiplomat.h"
#include "../../../Core/Window/Diplomat/WindowContextToolLender/WindowContextToolLender.h"
#include "../../../Core/Window/Diplomat/WindowContextToolLender/WindowContextToolLenderLicences.h"

#include "../../../Core/Device/Diplomat/DeviceContextDiplomat.h"
#include "../../../Core/Device/Diplomat/DeviceContextCommandExecutor/DeviceContextCommandExecutor.h"
#include "../../../Core/Device/Diplomat/DeviceContextCommandExecutor/DeviceCmdExecutorLicences.h"

#include "../../../Core/DescriptorHeap/Diplomat/DescriptorHeapContextDiplomat.h"
#include "../../../Core/DescriptorHeap/Diplomat/DescriptorHeapToolLender/DescriptorHeapToolLender.h"
#include "../../../Core/DescriptorHeap/Diplomat/DescriptorHeapToolLender/DescriptorHeapToolLenderLicences.h"
#include "../../../Core/DescriptorHeap/ViewCreator/ViewCreator.h"

#include "../../../../../External/AI/ImGui/ImGuiVisual.h"


void DebugContext::ImGuiDebugger::SetUpper::InitializeImGui
(
	NexusFieldProof proof_,
	WindowContextDiplomat& windowContextDip_,
	DeviceContextDiplomat& deviceContextDip_,
	DescriptorHeapContextDiplomat& descriptorHeapContextDip_
)
{
#ifndef NDEBUG

	//ウィンドウのハンドルを借りる
	auto& windowHandle = windowContextDip_.Access<WindowContext::ToolLender>().
		Lend<HWND>(WindowContext::ToolLender::LicenceType<HWND>{});

	//srvUavのディスクリプタヒープとビュークリエイターを借りる
	auto& descriptorHeapToolLender = 
		descriptorHeapContextDip_.Access<DescriptorHeapContext::ToolLender>();
	auto* srvDescriptorHeap = 
		&descriptorHeapToolLender.Lend<ID3D12DescriptorHeap>(DescriptorHeapContext::ToolLender::LicenceType<ID3D12DescriptorHeap>{});
	auto& viewCreator = 
		descriptorHeapToolLender.Lend<DescriptorHeapContext::ViewCreator>(DescriptorHeapContext::ToolLender::LicenceType<DescriptorHeapContext::ViewCreator>{});

	//予約しておいたImGui用のdescriptorHeapのハンドル
	auto const& imguiHandle = viewCreator.WatchReservedHeapHandles
		<DescriptorHeapContext::ViewCreator::HeapType::kSRVUAV>((UINT)DescriptorHeapContext::ViewCreator::ReservedSrvIndex::kImGui);

	IMGUI_CHECKVERSION();

	ImGui::CreateContext();

	ImGui_ImplWin32_Init(windowHandle);

	//deviceが必要なImGui初期化関数を呼んでもらう
	deviceContextDip_.Access<DeviceContext::CommandExecutor>().
	CallImGuiInit
	(
		DeviceContext::CommandExecutor::DebugContextProof{},
		ProjectConfig::Render::kSwapChainBufferFormat,
		srvDescriptorHeap,
		imguiHandle.cpu,
		imguiHandle.gpu
	);

	//AIに書いてもらったビジュアル設定
	ImGuiVisualAI::ApplyModernStyle();


	Logger::Log("Complete ImGui Initializing", "ImGuiSetUpper.cpp");

#endif
}
