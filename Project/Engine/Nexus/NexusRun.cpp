#include "Nexus.h"

///+///////////////////////////////////////////////////////////////////////////////////////////////////////////////////
#include "../LowerLayer/Dx12/DescriptorHeap/DescriptorHeapContext.h"
///+///////////////////////////////////////////////////////////////////////////////////////////////////////////////////
#include "../LowerLayer/Dx12/SwapChain/Diplomat/SwapChainContextDiplomat.h"
#include "../LowerLayer/Dx12/SwapChain/Diplomat/ExecutionAgent/SwapChainExecutionAgent.h"
///+///////////////////////////////////////////////////////////////////////////////////////////////////////////////////
#include "../LowerLayer/Dx12/Command/Diplomat/CommandContextDiplomat.h"
#include "../LowerLayer/Dx12/Command/Diplomat/ExecutionAgent/CommandContextExecutionAgent.h"
///+///////////////////////////////////////////////////////////////////////////////////////////////////////////////////
#include "../MiddleLayer/Scene/Diplomat/SceneContextDiplomat.h"
#include "../MiddleLayer/Scene/Diplomat/ExecutionAgent/SceneExecutionAgent.h"
///+///////////////////////////////////////////////////////////////////////////////////////////////////////////////////
#include "../LowerLayer/Buffer/BufferContext.h"
///+///////////////////////////////////////////////////////////////////////////////////////////////////////////////////
#include "../MiddleLayer/Render/Diplomat/RenderContextDiplomat.h"
#include "../MiddleLayer/Render/Diplomat/ExecutionAgent/RenderContextExecutionAgent.h"
///+///////////////////////////////////////////////////////////////////////////////////////////////////////////////////
#include "../LowerLayer/DebugSystem/Diplomat/DebugContextDiplomat.h"
#include "../LowerLayer/DebugSystem/Diplomat/ExecutionAgent/DebugExecutionAgent.h"
///+///////////////////////////////////////////////////////////////////////////////////////////////////////////////////
#include "../LowerLayer/Platform/Input/Diplomat/InputContextDiplomat.h"
#include "../LowerLayer/Platform/Input/Diplomat/ExecutionAgent/InputExecutionAgent.h"
///+///////////////////////////////////////////////////////////////////////////////////////////////////////////////////
#include "../LowerLayer/Platform/Frame/Diplomat/FrameContextDiplomat.h"
#include "../LowerLayer/Platform/Frame/Diplomat/ExecutionAgent/FrameExecutionAgent.h"
///+///////////////////////////////////////////////////////////////////////////////////////////////////////////////////
#include "../LowerLayer/Platform/Audio/Diplomat/AudioContextDiplomat.h"
#include "../LowerLayer/Platform/Audio/Diplomat/ExecutionAgent/AudioExecutionAgent.h"




void Nexus::Run(aFourthProof proof_)
{
	//SwapChainContextの代行クラス
	auto& swap_ExecutionAgent	= swapChainContext->RefDiplomat().Access<SwapChainContext::ExecutionAgent>();
	//CommandContextの代行クラス
	auto& cmd_Diplomat			= commandContext->RefDiplomat();
	auto& cmd_ExecutionAgent	= cmd_Diplomat.Access<CommandContext::ExecutionAgent>();
	//SceneContextの代行クラス
	auto& scene_ExecutionAgent	= sceneContext->RefDiplomat().Access<SceneContext::ExecutionAgent>();
	//RenderContextの代行クラス
	auto& render_ExecutionAgent = renderContext->RefDiplomat().Access<RenderContext::ExecutionAgent>();
	//DebugContextの代行クラス
	auto& debug_Diplomat		= debugContext->RefDiplomat();
	auto& debug_ExecutionAgent  = debug_Diplomat.Access<DebugContext::ExecutionAgent>();
	//InputContextの代行クラス
	auto& input_ExecutionAgent  = inputContext->RefDiplomat().Access<InputContext::ExecutionAgent>();
	//FrameContextの代行クラス
	auto& frame_ExecutionAgent  = frameContext->RefDiplomat().Access<FrameContext::ExecutionAgent>();
	//AudioContextの代行クラス
	auto& audio_ExecutionAgent  = audioContext->RefDiplomat().Access<AudioContext::ExecutionAgent>();


	//フレームレートの制御を行う
	frame_ExecutionAgent.ControlFrameRate(FrameContext::NexusFieldProof{});

	//ImGuiのフレーム開始関数を呼ぶ
	debug_ExecutionAgent.BeginImGuiNewFrame(DebugContext::NexusFieldProof{});

	//デバイスからの入力を取得する
	input_ExecutionAgent.RunInputInterface(InputContext::NexusFieldProof{});

	//シーンの更新処理
	scene_ExecutionAgent.RunScenePipeline(SceneContext::NexusFieldProof{}, debug_Diplomat);

	//サウンドのデバッグ、鳴り終わった効果音の削除など
	audio_ExecutionAgent.UpdateAudio(AudioContext::NexusFieldProof{}, debug_Diplomat);

	//フレームインデックスをスワップチェーンから取得
	auto const frameIndex = swap_ExecutionAgent.GetFrameIndex(SwapChainContext::NexusFieldProof{});






	//　↑GPUと関係ない処理↑
	//////////////////////////////////////////////////////////////////////////////////////////////////////////
	//////////////////////////////////////////////////////////////////////////////////////////////////////////
	//////////////////////////////////////////////////////////////////////////////////////////////////////////
	//　↓GPUと関係ある処理(バッチング、描画コマンドなど)↓




	//コマンドの記録開始
	cmd_ExecutionAgent.StartRecordingCommands(CommandContext::NexusFieldProof{}, frameIndex);

	//シーンデータのバッファへのバッチング
	scene_ExecutionAgent.BatchSceneData
	(
		SceneContext::NexusFieldProof{},
		frameIndex,
		modelContext->RefDiplomat(),
		cameraContext->RefDiplomat(),
		bufferContext->RefDiplomat(),
		materialContext->RefDiplomat(),
		lightContext->RefDiplomat()
	);

	//全ての描画コマンドはここに(ImGuiも)
	render_ExecutionAgent.RenderGraphRun
	(
		RenderContext::NexusFieldProof{},
		frameIndex,
		descriptorHeapContext->RefDiplomat(),
		cmd_Diplomat,
		bufferContext->RefDiplomat(),
		sceneContext->RefDiplomat(),
		swapChainContext->RefDiplomat(),
		debug_Diplomat,
		lightContext->RefDiplomat()
	);

	//コマンドを送る
	cmd_ExecutionAgent.ExecuteCommands(CommandContext::NexusFieldProof{},frameIndex);


	//表示
	swap_ExecutionAgent.Present(SwapChainContext::NexusFieldProof{});
}
