#include "PreCompileHeader.h"
#include "DebugExecutionAgent.h"
#include "DebugAgentLicences.h"
#include "../../Runtime/ImGuiDebugger/MiniWindow/MiniWindow.h"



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

bool DebugContext::ExecutionAgent::IsPlaying(RelatedMiniWindowProof proof_) const
{
	return imGuiDebugger->RefMiniWindow(AgentKey{}).IsPlaying();
}

//1フレーム進むボタンを押したかどうか
bool DebugContext::ExecutionAgent::ConsumeStepRequest(RelatedMiniWindowProof proof_)
{
	return imGuiDebugger->RefMiniWindow(AgentKey{}).ConsumeStepRequest();
}

//リセットボタンを押したかどうか
bool DebugContext::ExecutionAgent::ConsumeResetRequest(RelatedMiniWindowProof proof_)
{
	return imGuiDebugger->RefMiniWindow(AgentKey{}).ConsumeResetRequest();
}

void DebugContext::ExecutionAgent::Finalize(NexusFieldProof proof_)
{
	debugContext.Finalize(proof_, AgentKey{});
}


