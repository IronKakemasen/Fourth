#pragma once

//エンジンのインターフェースクラス
template<typename... SceneTypes>
class aFourth;

class DeviceContext; class CommandContext;
class DescriptorHeapContext; class SwapChainContext;

class BufferContext;

class WindowContext; class InputContext;
class AudioContext; class FrameContext;

class ShaderContext; class PSO_Context;
class RootSignatureContext;class ModelContext; 
class TextureContext;class CameraContext; 
class MaterialContext; class LightContext;

class DebugContext;

class SceneContext; class GameObjectContext;
class RenderContext;


//交易場
class Nexus
{
public:

	//エンジンクラスしかインスタンス化はさせません
	struct aFourthProof;

	Nexus(aFourthProof proof_);
	~Nexus();

	Nexus(const Nexus&) = delete;
	Nexus& operator=(const Nexus&) = delete;
	Nexus(Nexus&&) = delete;
	Nexus& operator=(Nexus&&) = delete;

	//更新処理
	void Run(aFourthProof proof_);

	//2段階目初期化
	void SecondaryInit(aFourthProof proof_);

	//エンジンインターフェースがシーンのインスタンス化のために必要
	template<typename ContextType>
	auto& AccessContext(aFourthProof const& proof_)
	{
		if		constexpr (std::is_same_v<ContextType, ModelContext>)		return *modelContext;
		else if constexpr (std::is_same_v<ContextType, CameraContext>)		return *cameraContext;
		else if constexpr (std::is_same_v<ContextType, SceneContext>)		return *sceneContext;
		else if constexpr (std::is_same_v<ContextType, GameObjectContext>)	return *gameObjectContext;
		else if constexpr (std::is_same_v<ContextType, MaterialContext>)	return *materialContext;
		else if constexpr (std::is_same_v<ContextType, InputContext>)		return *inputContext;
		else if constexpr (std::is_same_v<ContextType, FrameContext>)		return *frameContext;
		else if constexpr (std::is_same_v<ContextType, AudioContext>)		return *audioContext;
		else if constexpr (std::is_same_v<ContextType, LightContext>)		return *lightContext;
	}

private:

	//初期化・生成順序
	enum class InitSequence
	{
		kDebugContext,
		kDeviceContext,
		kWindowContext,
		kInputContext,
		kAudioContext,
		kFrameContext,
		kDescriptorHeapContext,
		kCommandContext,
		kBufferContext,
		kSwapChainContext,
		kShaderContext,
		kPSO_Context,
		kRootSignatureContext,
		kTextureContext,
		kMaterialContext,
		kModelContext,
		kGameObjectContext,
		kCameraContext,
		kLightContext,
		kSceneContext,
		//ここまではNexusのコンストラクタ


		//ここまでに、シーンの作成が完了してなければならない
		kInitScenePipeline,
		kRenderContext,

		InstantiateImguiDebugger,
		kUploadAllResources,
		kKickCommands,
		kDeleteBufferUploaderCache,
		kSortOutGlobalConstantBuffers,
		kDeleteModelDataCache,					///モデルデータキャッシュの削除は、アプリ層の初期化が終わったあと
		kWriteMaterialIndexGroupsArrBuffer,

		kEnd
	}nextInit = InitSequence::kDebugContext;

	//終了処理順序
	enum class FinalizeSequence
	{
		kCommandContext,
		kImGuiFinalization,
		kWindowContext,


		kEnd
	}nextFin = FinalizeSequence::kCommandContext;

	//デバッガー。DebugLayer, PointerValidator, LeakChecker
	std::unique_ptr<DebugContext> debugContext;
	//IDXGIFactory7、IDXGIAdapter4、ID3D12Device8を持ち、コアパーツによるコマンドを提供したりする
	std::unique_ptr<DeviceContext> deviceContext;
	//ウィンドウを制御するもの
	std::unique_ptr<WindowContext> windowContext;
	//キーボード、マウス、パッドの入力の制御をする
	std::unique_ptr<InputContext> inputContext;
	//サウンドの読み込み、再生などのインターフェースを構築
	std::unique_ptr<AudioContext> audioContext;
	//フレームレートの制御を行う
	std::unique_ptr<FrameContext> frameContext;
	//DescriptorHeapを作り、各種バッファのviewを生成するツールを持つ
	std::unique_ptr<DescriptorHeapContext> descriptorHeapContext;
	//GPUバッファを生成・管理
	std::unique_ptr<BufferContext> bufferContext;
	//コマンド関連のコアパーツの管理
	std::unique_ptr<CommandContext> commandContext;
	//SwapChain周りを制御するもの
	std::unique_ptr<SwapChainContext> swapChainContext;
	//シェーダのコンパイル、データの保持
	std::unique_ptr<ShaderContext> shaderContext;
	//PSOの生成とデータの保持
	std::unique_ptr<PSO_Context> pso_context;
	//ルートシグネチャの生成とデータの保持
	std::unique_ptr<RootSignatureContext> rootSignatureContext;
	//PSOの管理、描画パスの構築
	std::unique_ptr<RenderContext> renderContext;
	//ゲームオブジェクトの生成、管理
	std::unique_ptr<GameObjectContext> gameObjectContext;
	//マテリアルバッファの作成、ディスパッチ
	std::unique_ptr<MaterialContext> materialContext;
	//モデルクラスの生成、管理
	std::unique_ptr<ModelContext> modelContext;
	//テクスチャファイルの読み込み、データ保持
	std::unique_ptr<TextureContext> textureContext;
	//カメラの定義、作成、バッチング処理
	std::unique_ptr<CameraContext> cameraContext;
	//ライトの作成、管理、バッチング処理
	std::unique_ptr<LightContext> lightContext;
	//シーンの作成、保持、コントロール、シーンデータのバッチングを行う
	std::unique_ptr<SceneContext> sceneContext;


	//一段階目初期化
	void PrimaryInit();

	//各Contextクラスの具現化、初期化を行う
	template<InitSequence initSequence>
	void Init();

	///簡易だけども初期化順序制御を行いながら初期化する
	template<InitSequence next_>
	void InitializeInSequence()
	{
		ErrorMessageOutput::Assert::DetectError
		(
			nextInit == next_ ,
			"初期化が正常に行われていない可能性がある",
			"Nexus.h"
		);

		Init<next_>();

		nextInit = InitSequence((UINT)nextInit + 1);
	}

	//終了処理を行う
	template<FinalizeSequence finalizeSequence>
	void Finalize();

	///終了処理バージョン
	template<FinalizeSequence next_>
	void FinalizeInSequence()
	{
		ErrorMessageOutput::Assert::DetectError
		(
			nextFin == next_,
			"終了処理が正常に行われていない可能性がある",
			"Nexus.h"
		);

		Finalize<next_>();

		nextFin = FinalizeSequence((UINT)nextFin + 1);
	}

};

struct Nexus::aFourthProof
{
private:

	template<typename... SceneTypes>
	friend class aFourth;

	explicit aFourthProof() = default;
};



template<>
void Nexus::Init<Nexus::InitSequence::kDebugContext>();
template<>
void Nexus::Init<Nexus::InitSequence::kDeviceContext>();
template<>
void Nexus::Init<Nexus::InitSequence::kWindowContext>();
template<>
void Nexus::Init<Nexus::InitSequence::kDescriptorHeapContext>();
template<>
void Nexus::Init<Nexus::InitSequence::kBufferContext>();
template<>
void Nexus::Init<Nexus::InitSequence::kCommandContext>();
template<>
void Nexus::Init<Nexus::InitSequence::kSwapChainContext>();
template<>
void Nexus::Init<Nexus::InitSequence::kShaderContext>();
template<>
void Nexus::Init<Nexus::InitSequence::kPSO_Context>();
template<>
void Nexus::Init<Nexus::InitSequence::kRootSignatureContext>();
template<>
void Nexus::Init<Nexus::InitSequence::kTextureContext>();
template<>
void Nexus::Init<Nexus::InitSequence::kModelContext>();
template<>
void Nexus::Init<Nexus::InitSequence::kCameraContext>();
template<>
void Nexus::Init<Nexus::InitSequence::kSceneContext>();
template<>
void Nexus::Init<Nexus::InitSequence::kRenderContext>();
template<>
void Nexus::Init<Nexus::InitSequence::kUploadAllResources>();
template<>
void Nexus::Init<Nexus::InitSequence::kKickCommands>();
template<>
void Nexus::Init<Nexus::InitSequence::kDeleteBufferUploaderCache>();
template<>
void Nexus::Init<Nexus::InitSequence::kSortOutGlobalConstantBuffers>();
template<>
void Nexus::Init<Nexus::InitSequence::kDeleteModelDataCache>();
template<>
void Nexus::Init<Nexus::InitSequence::kGameObjectContext>();
template<>
void Nexus::Init<Nexus::InitSequence::kMaterialContext>();
template<>
void Nexus::Init<Nexus::InitSequence::kWriteMaterialIndexGroupsArrBuffer>();
template<>
void Nexus::Init<Nexus::InitSequence::InstantiateImguiDebugger>();
template<>
void Nexus::Init<Nexus::InitSequence::kInputContext>();
template<>
void Nexus::Init<Nexus::InitSequence::kAudioContext>();
template<>
void Nexus::Init<Nexus::InitSequence::kFrameContext>();
template<>
void Nexus::Init<Nexus::InitSequence::kInitScenePipeline>();
template<>
void Nexus::Init<Nexus::InitSequence::kLightContext>();




template<>
void Nexus::Finalize<Nexus::FinalizeSequence::kWindowContext>();
template<>
void Nexus::Finalize<Nexus::FinalizeSequence::kCommandContext>();
template<>
void Nexus::Finalize<Nexus::FinalizeSequence::kImGuiFinalization>();
