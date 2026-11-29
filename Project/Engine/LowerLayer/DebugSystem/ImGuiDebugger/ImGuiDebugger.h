#pragma once
#include "../DebugContext.h"


class DebugContext::ImGuiDebugger
{
	class SetUpper;
	class InspectorWindow;
	class SceneViewWindow;
	class WorkspaceWindow;

public:

	class HierarchyWindow;

	ImGuiDebugger
	(
		NexusFieldProof proof_,
		WindowContextDiplomat& windowContextDip_,
		DeviceContextDiplomat& deviceContextDip_,
		DescriptorHeapContextDiplomat& descriptorHeapContextDip_
	);

	~ImGuiDebugger();

	void BeginNewFrame
	(
		NexusFieldProof proof_,
		AgentKey key_
	);

	void Render
	(
		AgentKey key_,
		D3D12_GPU_DESCRIPTOR_HANDLE finalRefBufferGpuHandle_,
		CommandContextDiplomat& commandContextDiplomat_
	);

	HierarchyWindow& RefHierarchyWindow(AgentKey key_);

private:

	//commandListにImguiの描画コマンドを積む
	void RenderDrawData(CommandContextDiplomat& commandContextDiplomat_);

	std::unique_ptr<HierarchyWindow> hierarchyWindow;
	std::unique_ptr<SceneViewWindow> sceneViewWindow;
	std::unique_ptr<WorkspaceWindow> workspaceWindow;
	std::unique_ptr<InspectorWindow> inspectorWindow;

};

