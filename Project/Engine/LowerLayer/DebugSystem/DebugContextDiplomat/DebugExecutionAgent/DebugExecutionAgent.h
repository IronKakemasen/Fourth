#pragma once
#include "../../ImGuiDebugger/ImGuiDebugger.h"

class DebugContext::ExecutionAgent
{
public:

	struct RenderContextProof;
	//インスペクターウィンドウに書き込む者の証
	struct InspectorWindowWriterLicence;


	ExecutionAgent
	(
		NexusFieldProof proof_,
		DebugContext& debugContext_
	);

	//ヒエラルキーウィンドウに名前を登録する
	template<typename ProofType>
	void AddToHierarchyWindowAsActive(ProofType proof_ , std::string const& name_);
	template<typename ProofType>
	void AddToHierarchyWindowAsInActive(ProofType proof_, std::string const& name_);

	//インスペクターウィンドウでフォーカスしている名前とタグを返す
	std::pair<ImGuiDebugger::InspectorDealClasses, std::string const*> const& 
		WatchCurrentFocusedNameTag(InspectorWindowWriterLicence licence_);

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

