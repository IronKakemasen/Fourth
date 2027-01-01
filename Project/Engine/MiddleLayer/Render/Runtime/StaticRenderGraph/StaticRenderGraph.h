#pragma once
#include "../../RenderContext.h"

//外部
#include "../../../../LowerLayer/Buffer/BufferDefinition/BufferTraits.h"

class RenderCmdWrapper;
class DescriptorHeapContextDiplomat;
class CommandContextDiplomat;
class SceneContextDiplomat;
class DebugContextDiplomat;
class LightContextDiplomat;

class RenderContext::StaticRenderGraph
{
	//レンダーグラフの初期化手助けクラス
	class PSO_Builder;
	class PathBuilder;
	class RootSigBuilder;
	class PassSetUpper;
	class FinalRenderingSetupper;

	//Pathのランタイムを制御する
	class PathOperator;
	//共通描画コマンドをたたく
	class CommonCmdExecutor;
	//最終描画をする
	class FinalRenderer;
	//デバッグをする
	class Debugger;

public:

	StaticRenderGraph
	(
		NexusFieldProof proof_,
		RenderPathAssembler& pathAssembler_,
		RenderPassCreator& renderPassCreator_,
		RenderPassContainer& passContainer_,
		PSO_PoolDispatcher& psoDispatcher_,
		RootSignatureContextDiplomat& rootSignatureContextDiplomat_,
		BufferContextDiplomat& bufferContextDiplomat_,
		ModelContextDiplomat& modelContextDiplomat_,
		PSO_ContextDiplomat& pso_ContextDiplomat_,
		ShaderContextDiplomat& shaderContextDiplomat_
	);

	~StaticRenderGraph();

	void Run
	(
		NexusFieldProof proof_,
		AgentKey key_,
		UINT const frameIndex_,
		DescriptorHeapContextDiplomat& descriptorHeapContextDiplomat_,
		CommandContextDiplomat& commandContextDiplomat_,
		BufferContextDiplomat& bufferContextDiplomat_,
		SceneContextDiplomat& sceneContextDiplomat_,
		SwapChainContextDiplomat& swapChainContextDiplomat_,
		DebugContextDiplomat& debugContextDiplomat_,
		LightContextDiplomat& lightContextDiplomat_
	);

private:

	struct BuildOutput
	{
		struct RootSigBuilder
		{
			//描画用巨大共通ルートシグネチャ
			ID3D12RootSignature* graphicsRootSig;
		};

		struct PathBuilder
		{
			//全てのPathのアドレス。本体は別コンテナクラスが所有。制御シーケンス通りにソートされている
			std::vector<PathBehavior*> sortedAllPathPtr;
		};

		struct PassSetUpper
		{
			///全てのパスが参照するバッファのIDが横一列に詰まっている
			///このIDを辿って、ランタイムの一歩目にsrvHeapIndexを詰めていく
			///極力static_castで高速にキャストしたいので分別しておく
			std::vector<BufferTraits::BufferTag> refBufferTagTrace;
			static constexpr UINT kNumRefBufferType = 2;
			std::array<std::vector<BufferUniqueID>, kNumRefBufferType > refBuffersArr;
			
			///パスが参照するバッファのsrvHeapIndexを詰めるためのバッファのID
			///UploadStructuredBufferなのでダブルです。中身の初期化もしていません
			BufferUniqueID targetFillInRefBufferID;
			
			//フロントバッファで参照する最終カラーバッファのID
			BufferUniqueID finalColorBufferID = kInvalid;
		};

		struct PSO_Builder
		{
			ID3D12PipelineState* finalRenderingPso;
		};

		PSO_Builder pso_Builder;
		RootSigBuilder rootSigBuilder;
		PathBuilder pathBuilder;
		PassSetUpper passSetUpper;
	};

	BuildOutput Build
	(
		NexusFieldProof proof_,
		RenderPathAssembler& pathAssembler_,
		PSO_PoolDispatcher& psoDispatcher_,
		RenderPassCreator& renderPassCreator_,
		RenderPassContainer& passContainer_,
		RootSignatureContextDiplomat& rootSignatureContextDiplomat_,
		BufferContextDiplomat& bufferContextDiplomat_,
		ModelContextDiplomat& modelContextDiplomat_,
		PSO_ContextDiplomat& pso_ContextDiplomat_,
		ShaderContextDiplomat& shaderContextDiplomat_
	);

	//Pathの更新処理を呼ぶ
	std::unique_ptr<PathOperator> pathOperator;
	//共通の描画コマンドをたたく
	std::unique_ptr<CommonCmdExecutor> commonCmdExecutor;	
	//スワップチェーンバッファに最終描画結果を表示する
	std::unique_ptr<FinalRenderer> finalRenderer;
	//描画関連のデバッグをする
	std::unique_ptr<Debugger> debugger;


	
};

