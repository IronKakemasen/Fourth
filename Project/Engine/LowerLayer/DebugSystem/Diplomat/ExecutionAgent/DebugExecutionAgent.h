#pragma once

#include "../../Runtime/ImGuiDebugger/HierarchyWindow/HierarchyWindow.h"
#include "../../Runtime/ImGuiDebugger/InspectorWindow/InspectorWindow.h"
#include "../../Runtime/ImGuiDebugger/WorkspaceWindow/WorkspaceWindow.h"


class DebugContext::ExecutionAgent
{
public:

	struct RenderContextProof;
	//インスペクターウィンドウに書き込む者の証
	struct InspectorWindowWriterLicence;
	//ミニウィンドウのUIボタンのリアクション結果を受け取れるものの証
	struct RelatedMiniWindowProof;

	ExecutionAgent
	(
		NexusFieldProof proof_,
		DebugContext& debugContext_
	);

	//ヒエラルキーウィンドウのアクティブリストバージョンに名前を登録する
	template<typename DisplayClass>
	void AddToHierarchyWindowAsActive(std::string const& name_)
	{
		AgentKey key;

		imGuiDebugger->RefHierarchyWindow(key).AddToActiveList<DisplayClass>(key,name_);
	}
	//その非アクティブリストバージョン
	template<typename DisplayClass>
	void AddToHierarchyWindowAsInActive(std::string const& name_)
	{
		AgentKey key;

		imGuiDebugger->RefHierarchyWindow(key).AddToInActiveList<DisplayClass>(key, name_);
	}

	//ワークスペースウィンドウでフォーカスするものとして登録する
	template<typename FocusableClass>
	void FocusInWorkspaceWindow(std::string const& name_)
	{
		AgentKey key;

		imGuiDebugger->RefWorkspaceWindow(key).Focus<FocusableClass>(name_);
	}

	//インスペクターウィンドウでフォーカスしている名前を返す
	template<typename ClassType>
	std::string WatchCurrentFocusedName(InspectorWindowWriterLicence licence_)
	{
		AgentKey key;

		return imGuiDebugger->RefInspectorWindow(key).WatchCurSelectName<ClassType>(key);
	}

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

	//再生中か
	bool IsPlaying(RelatedMiniWindowProof proof_) const;

	//1フレーム進むボタンを押したかどうか
	bool ConsumeStepRequest(RelatedMiniWindowProof proof_);

	//リセットボタンを押したかどうか
	bool ConsumeResetRequest(RelatedMiniWindowProof proof_);

	//ImGuiDebuggerを削除する
	void Finalize(NexusFieldProof proof_);

private:

	DebugContext& debugContext;
	ImGuiDebugger* imGuiDebugger = nullptr;

};

