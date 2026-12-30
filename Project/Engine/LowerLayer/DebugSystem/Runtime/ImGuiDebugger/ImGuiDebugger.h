#pragma once
#include "../../DebugContext.h"


class DebugContext::ImGuiDebugger
{
private:

	class SetUpper;
	class SceneViewWindow;

	//各ウィンドウが取り扱うクラスのタグ。共有するのでここで定義
	//新しく追加したら、Traitsと呼び出しの追加などなど。といってもそんな種類はないはず

	//インスペクターウィンドウで取り扱えるクラスのタグ。
	//基本的に、他ウィンドウのタグはすべて内包しているはず
	enum class InspectorDealClasses
	{
		kGameObject,
		kCamera,
		kModel,
		kLight,

		kSound,

		kCount
	};

	enum class HierarchyDealClasses
	{
		kGameObject = InspectorDealClasses::kGameObject,
		kCamera = InspectorDealClasses::kCamera,
		kModel = InspectorDealClasses::kModel,
		kLight = InspectorDealClasses::kLight,

		kCount
	};

	enum class WorkspaceDealClasses
	{
		kSound = InspectorDealClasses::kSound,

		kCount
	};


public:

	class HierarchyWindow;
	class InspectorWindow;
	class WorkspaceWindow;
	class MiniWindow;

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
	InspectorWindow& RefInspectorWindow(AgentKey key_);
	MiniWindow& RefMiniWindow(AgentKey key_);
	WorkspaceWindow& RefWorkspaceWindow(AgentKey key_);

	//現在インスペクターウィンドウでフォーカスしているクラスのタグとその名前
	std::pair<InspectorDealClasses, std::string> const& WatchCurrentSelectTagName(AgentKey key_) const;

private:

	//commandListにImguiの描画コマンドを積む
	void RenderDrawData(CommandContextDiplomat& commandContextDiplomat_);

	//インスペクターウィンドウでフォーカスする対象を定める
	std::pair<DebugContext::ImGuiDebugger::InspectorDealClasses, std::string> DecideCurrentSelectTagName
	(
		std::pair<HierarchyDealClasses, std::string const*> const& hierarchySelection_
	);

	//デバッグウィンドウ群
	std::unique_ptr<HierarchyWindow> hierarchyWindow;
	std::unique_ptr<SceneViewWindow> sceneViewWindow;
	std::unique_ptr<WorkspaceWindow> workspaceWindow;
	std::unique_ptr<InspectorWindow> inspectorWindow;
	std::unique_ptr<MiniWindow>		 miniWindow;

};


