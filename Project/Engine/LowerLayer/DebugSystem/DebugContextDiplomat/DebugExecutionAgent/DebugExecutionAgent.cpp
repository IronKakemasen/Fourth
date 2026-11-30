#include "PreCompileHeader.h"
#include "DebugExecutionAgent.h"
#include "DebugAgentLicences.h"
#include "../../ImGuiDebugger/ImGuiDebugger.h"
#include "../../ImGuiDebugger/HierarchyWindow/HierarchyWindow.h"
#include "../../ImGuiDebugger/HierarchyWindow/HierarchyWindowProof.h"



DebugContext::ExecutionAgent::ExecutionAgent
(
	NexusFieldProof proof_, 
	DebugContext& debugContext_
):debugContext(debugContext_)
{

}

void DebugContext::ExecutionAgent::SetImGuiDebuggerPtr
(
	NexusFieldProof proof_,
	ImGuiDebugger* imGuiDebugger_
)
{
	imGuiDebugger = imGuiDebugger_;
}

void DebugContext::ExecutionAgent::InstantiateImguiDebugger
(
	NexusFieldProof proof_,
	WindowContextDiplomat& windowContextDip_,
	DeviceContextDiplomat& deviceContextDip_,
	DescriptorHeapContextDiplomat& descriptorHeapContextDip_
)
{
	debugContext.InstantiateImguiDebugger
	(
		proof_,
		AgentKey{},
		windowContextDip_,
		deviceContextDip_,
		descriptorHeapContextDip_
	);
}

void DebugContext::ExecutionAgent::BeginImGuiNewFrame
(
	NexusFieldProof proof_
)
{
	imGuiDebugger->BeginNewFrame(proof_, AgentKey{});
}

void DebugContext::ExecutionAgent::RenderImGui
(
	RenderContextProof proof_,
	D3D12_GPU_DESCRIPTOR_HANDLE finalRefBufferGpuHandle_,
	CommandContextDiplomat& commandContextDiplomat_
)
{
	imGuiDebugger->Render(AgentKey{}, finalRefBufferGpuHandle_,commandContextDiplomat_);
}

std::pair<DebugContext::ImGuiDebugger::InspectorDealClasses, std::string const*> const& 
DebugContext::ExecutionAgent::WatchCurrentFocusedNameTag(InspectorWindowWriterLicence licence_)
{
	return imGuiDebugger->WatchCurrentSelectTagName(AgentKey{});
}


template<>
void DebugContext::ExecutionAgent::AddToHierarchyWindowAsActive
(DebugContext::ImGuiDebugger::HierarchyWindow::GameObjectContextProof proof_, std::string const& name_)
{
	AgentKey key;

	imGuiDebugger->RefHierarchyWindow(key).AddToActiveList<DebugContext::ImGuiDebugger::HierarchyWindow::GameObjectContextProof>
		(key, proof_, name_);
}

template<>
void DebugContext::ExecutionAgent::AddToHierarchyWindowAsInActive
(DebugContext::ImGuiDebugger::HierarchyWindow::GameObjectContextProof proof_, std::string const& name_)
{
	AgentKey key;

	imGuiDebugger->RefHierarchyWindow(key).AddToInActiveList<DebugContext::ImGuiDebugger::HierarchyWindow::GameObjectContextProof>
		(key, proof_,name_);
}




template<>
void DebugContext::ExecutionAgent::AddToHierarchyWindowAsActive
(DebugContext::ImGuiDebugger::HierarchyWindow::GameObjectContextProof proof_, std::string const& name_);

template<>
void DebugContext::ExecutionAgent::AddToHierarchyWindowAsInActive
(DebugContext::ImGuiDebugger::HierarchyWindow::GameObjectContextProof proof_, std::string const& name_);
