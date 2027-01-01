#pragma once
#include "../StaticRenderGraph.h"
#include "../../../../../LowerLayer/RenderStateComponent.h"


class RenderContext::StaticRenderGraph::Debugger
{
	class WorkspaceWindow
	{
	public:

		void ExpandToolsInWindow
		(
			PathOperator& pathOperator_,
			RenderCmdWrapper& renderCmdWrapper_,
			BufferContextDiplomat& bufferContextDiplomat_,
			DebugContextDiplomat& debugContextDiplomat_
		);

	private:

		//書き込んだレンダーターゲット達のサムネを表示
		void ShowRenderTargetsThumbnail
		(
			PathOperator& pathOperator_,
			RenderCmdWrapper& renderCmdWrapper_,
			BufferContextDiplomat& bufferContextDiplomat_,
			DebugContextDiplomat& debugContextDiplomat_
		);

		//ワークスペースウィンドウでクリックしたレンダーターゲットのサムネを
		//大きいウィンドウで出力する
		void CreateAnotherViewWindow();
		//レンダリングの設定を変更する
		void ChangeRenderingSettings(PathOperator& pathOperator_);
		//選択したサムネイルのレンダーターゲットのハンドルと名前をセットする
		void SetRenderingHandle(std::pair<std::string, D3D12_GPU_DESCRIPTOR_HANDLE> const& src_);
		//selectedHandleCacheArrに格納されている情報をもとにウィンドウを作る
		void ShowAnotherViewWindow();
		void Select(std::pair<std::string, D3D12_GPU_DESCRIPTOR_HANDLE> const& src_,UINT index_);
		bool IsShowing(std::string const& passName_);

		//同時に存在できるビューウィンドウの数
		static constexpr UINT kNumAnotherViewWindowLimit = 2;
		RenderStateComponent::FillMode curDebugFillMode = RenderStateComponent::FillMode::kSolid;
		//選択したサムネイルのキャッシュ
		std::array<std::pair<std::string, D3D12_GPU_DESCRIPTOR_HANDLE>, kNumAnotherViewWindowLimit> selectedHandleCacheArr;
		//ウィンドウ作成・アクティブ検知用に選択したパスの名前とビューハンドルを記録しておく
		std::unordered_map<std::string, bool> passNamesActiveFlagMap;
	};

public:

	Debugger(NexusFieldProof proof_);

	void Debug
	(
		PathOperator& pathOperator_,
		RenderCmdWrapper& renderCmdWrapper_,
		BufferContextDiplomat& bufferContextDiplomat_,
		DebugContextDiplomat& debugContextDiplomat_
	);

private:
	
	WorkspaceWindow workspaceWindow;


};

