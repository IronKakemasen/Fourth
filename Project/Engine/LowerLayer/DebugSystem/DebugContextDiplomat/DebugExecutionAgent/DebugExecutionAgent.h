#pragma once
#include "../../DebugContext.h"

class DebugContext::ExecutionAgent
{
public:

	struct RenderContextProof;

	ExecutionAgent
	(
		NexusFieldProof proof_,
		DebugContext& debugContext_
	);

	template<typename ProofType>
	void AddToHierarchyWindowAsActive(ProofType proof_ , std::string const& name_);

	template<typename ProofType>
	void AddToHierarchyWindowAsInActive(ProofType proof_, std::string const& name_);

	void InstantiateImguiDebugger
	(
		NexusFieldProof proof_,
		WindowContextDiplomat& windowContextDip_,
		DeviceContextDiplomat& deviceContextDip_,
		DescriptorHeapContextDiplomat& descriptorHeapContextDip_
	);

	void BeginImGuiNewFrame
	(
		NexusFieldProof proof_
	);

	void RenderImGui
	(
		RenderContextProof proof_,
		D3D12_GPU_DESCRIPTOR_HANDLE finalRefBufferGpuHandle_,
		CommandContextDiplomat& commandContextDiplomat_
	);

	//対症療法的だが
	void SetImGuiDebuggerPtr
	(
		NexusFieldProof proof_,
		ImGuiDebugger* imGuiDebugger_
	);


private:

	DebugContext& debugContext;
	ImGuiDebugger* imGuiDebugger = nullptr;

};

