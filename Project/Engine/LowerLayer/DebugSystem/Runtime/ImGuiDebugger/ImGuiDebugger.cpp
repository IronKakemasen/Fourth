#include "PreCompileHeader.h"
#include "ImGuiDebugger.h"
#include "ImGuiSetUpper/ImGuiSetUpper.h"
#include "../ImGuiInclude.h"
#include "HierarchyWindow/HierarchyWindow.h"
#include "SceneViewWindow/SceneViewWindow.h"
#include "InspectorWindow/InspectorWindow.h"
#include "WorkspaceWindow/WorkspaceWindow.h"
#include "MiniWindow/MiniWindow.h"


//外部
#include "../../../Dx12/Command/CommandContextDiplomats.h"



namespace
{
	auto const fileName = "ImGuiDebugger.cpp";
}

DebugContext::ImGuiDebugger::ImGuiDebugger
(
	NexusFieldProof proof_,
	WindowContextDiplomat& windowContextDip_,
	DeviceContextDiplomat& deviceContextDip_,
	DescriptorHeapContextDiplomat& descriptorHeapContextDip_
) 
{

#ifndef NDEBUG

	SetUpper::InitializeImGui
	(
		proof_,
		windowContextDip_,
		deviceContextDip_,
		descriptorHeapContextDip_
	);

	hierarchyWindow = std::make_unique<HierarchyWindow>(proof_);
	Logger::Log("Instantiate: hierarchyWindow", fileName);

	sceneViewWindow = std::make_unique<SceneViewWindow>(proof_);
	Logger::Log("Instantiate: SceneViewWindow", fileName);

	workspaceWindow = std::make_unique<WorkspaceWindow>(proof_);
	Logger::Log("Instantiate: WorkspaceWindow", fileName);

	inspectorWindow = std::make_unique<InspectorWindow>(proof_);
	Logger::Log("Instantiate: InspectorWindow", fileName);

	miniWindow = std::make_unique<MiniWindow>(proof_);
	Logger::Log("Instantiate: miniWindow", fileName);

#endif // !NDEBUG

}

DebugContext::ImGuiDebugger::~ImGuiDebugger() 
{

#ifndef NDEBUG

	ImGui_ImplDX12_Shutdown();
	ImGui_ImplWin32_Shutdown();
	ImGui::DestroyContext();

#endif // !NDEBUG

}

void DebugContext::ImGuiDebugger::BeginNewFrame
(
	NexusFieldProof proof_,
	AgentKey key_
)
{
#ifndef NDEBUG

	ImGui_ImplDX12_NewFrame();
	ImGui_ImplWin32_NewFrame();
	ImGui::NewFrame();

	//ImGuiのレイアウトの都合上、こちらへ移動しました
	//ワークスペースウィンドウの表示
	workspaceWindow->Show();

	//ヒエラルキーウィンドウの表示
	std::pair<HierarchyDealClasses, std::string const*> hierarchySelect = hierarchyWindow->Show();

	//インスペクターウィンドウに渡す選択中クラスを決定する
	std::pair<InspectorDealClasses, std::string> curSelectTagName = 
		DecideCurrentSelectTagName(hierarchySelect);

	//インスペクターウィンドウの表示
	inspectorWindow->Show(curSelectTagName);

#endif

}

void DebugContext::ImGuiDebugger::Render
(
	AgentKey key_,
	D3D12_GPU_DESCRIPTOR_HANDLE finalRefBufferGpuHandle_,
	CommandContextDiplomat& commandContextDiplomat_
) 
{
	//シーンビューウィンドウの表示
	sceneViewWindow->Show(finalRefBufferGpuHandle_);

	miniWindow->Show();

	//commandListにImguiの描画コマンドを積む
	RenderDrawData(commandContextDiplomat_);

}

std::pair<DebugContext::ImGuiDebugger::InspectorDealClasses, std::string>
DebugContext::ImGuiDebugger::DecideCurrentSelectTagName
(
	std::pair<HierarchyDealClasses, std::string const*> const& hierarchySelection_
)
{
	std::pair<InspectorDealClasses, std::string> currentSelectTagName;
	auto workspaceSelection = workspaceWindow->PassFocuedTagName();

	//複数個所で同時にフォーカスされることはないはずなので競合は起きないと思う

	//ヒエラルキーウィンドウでフォーカスしたものがあれば
	if (hierarchySelection_.second)
	{
		currentSelectTagName.first = (InspectorDealClasses)UINT(hierarchySelection_.first);
		currentSelectTagName.second = *hierarchySelection_.second;
	}
	//ワークスペースウィンドウでフォーカスしたものがあれば
	else if (!workspaceSelection.second.empty())
	{
		currentSelectTagName.first = (InspectorDealClasses)UINT(workspaceSelection.first);
		currentSelectTagName.second = workspaceSelection.second;
	}

	return currentSelectTagName;
}


void DebugContext::ImGuiDebugger::RenderDrawData(CommandContextDiplomat& commandContextDiplomat_)
{

#ifndef NDEBUG

	//コマンドリストを借りる
	auto* cndList = &commandContextDiplomat_.Access<CommandContext::ToolLender>().
		Lend<ID3D12GraphicsCommandList6>(CommandContext::ToolLender::LicenceType<ID3D12GraphicsCommandList6>{});

	ImGui::Render();
	//commandListにImguiの描画コマンドを積む
	ImGui_ImplDX12_RenderDrawData(ImGui::GetDrawData(), cndList);

#endif

}


DebugContext::ImGuiDebugger::InspectorWindow& DebugContext::ImGuiDebugger::RefInspectorWindow(AgentKey key_)
{
	return *inspectorWindow;
}

DebugContext::ImGuiDebugger::HierarchyWindow& DebugContext::ImGuiDebugger::RefHierarchyWindow(AgentKey key_)
{
	return *hierarchyWindow;
}

DebugContext::ImGuiDebugger::MiniWindow& DebugContext::ImGuiDebugger::RefMiniWindow(AgentKey key_)
{
	return *miniWindow;
}

DebugContext::ImGuiDebugger::WorkspaceWindow& DebugContext::ImGuiDebugger::RefWorkspaceWindow(AgentKey key_)
{
	return *workspaceWindow;
}

