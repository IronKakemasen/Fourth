#include "PreCompileHeader.h"
#include "SceneBehavior.h"
#include "SceneOutput/SceneOutput.h"
#include "AllSceneInterfaceInclude.h"
#include "SceneConfig/SceneConfig.h"

//外部
#include "../../../LowerLayer/Resource/Camera/Runtime/CameraFrontlineSystems.h"
#include "../../../LowerLayer/Resource/Camera/CameraStructure/CameraDesc/CameraDesc.h"
//エンジン備え付けのカメラ
#include "../../../LowerLayer/Resource/Camera/PresetCameras/PresetCameraIncludes.h"

#include "../../../LowerLayer/Resource/Model/Runtime/FrontlineSystems/ModelFrontlineSystems.h"

#include "../../../LowerLayer/Resource/Material/Runtime/FrontSystems/MaterialFrontlineSystems.h"

#include "../../../LowerLayer/Platform/Input/Runtime/FrontlineSystems/InputFrontlineSystems.h"

#include "../../../LowerLayer/Platform/Frame/Runtime/FrontlineSystems/FrameFrontlineSystems.h"

#include "../../../LowerLayer/Platform/Audio/Runtime/FrontlineSystems/AudioFrontlineSystems.h"

using namespace ProjectConfig::Render;

namespace
{
	auto const fileName = "SceneBehavior.cpp";
}

SceneBehavior::SceneBehavior(InstancingLicense license_)
{
	output = std::make_unique<Output>();
}

SceneBehavior::~SceneBehavior() = default;

void SceneBehavior::Update(DebugContextDiplomat& debugContextDiplomat_)
{
	//シーンのインターフェースたち。ゲームオブジェクトやカメラの更新処理に渡す
	auto& runtimeInterface = *std::get<std::unique_ptr<SceneRuntimeInterface>>(interfaces);
	auto& debugInterface = *std::get<std::unique_ptr<SceneDebugInterface>>(interfaces);

	//フレームのスケーリング、再生・ストップを行う
	GetSystem<FrameContext::FrontlineSystems>()->Update(debugContextDiplomat_);

	//今のところライトのデバッグのみ
	GetSystem<LightContext::FrontlineSystems>()->Update(debugContextDiplomat_);

	//今のところモデルのデバッグのみ
	GetSystem<ModelContext::FrontlineSystems>()->Update(debugContextDiplomat_);

	//全トランスフォームのフレームフラグをリセットする
	ResetAllTransformFrameFlags();

	//ゲームオブジェクトの更新
	GetSystem<GameObjectContext::FrontlineSystems>()->Update
	(
		runtimeInterface,
		debugInterface,
		debugContextDiplomat_
	);
	
	//このシーンで使うカメラのアップデート
	output->usingCamera = GetSystem<CameraContext::FrontlineSystems>()->Update
	(
		runtimeInterface, 
		debugInterface,
		debugContextDiplomat_
	);

	//ゲームオブジェクトとカメラ以外のトランスフォームのアップデートを呼ぶ
	UpdateTransform();

	//入力システムの更新処理
	GetSystem<InputContext::FrontlineSystems>()->Update();

	//Staticののこりバッチング回数を1減らす
	output->leftStaticBatchingCnt--;
}


SceneBehavior::Output const& SceneBehavior::WatchSceneOutput()const 
{
	return *output; 
}

void SceneBehavior::DeleteInitInterface()
{
	std::get<std::unique_ptr<SceneInitInterface>>(interfaces).reset();
	Logger::Log("Delete SceneInitInterface", fileName);
}

void SceneBehavior::SeparateModels()
{
	GetSystem<ModelContext::FrontlineSystems>()->SeparateModels();
}

void SceneBehavior::InitAllGameObj(std::string const& sceneName_)
{
	GetSystem<GameObjectContext::FrontlineSystems>()->InitAllGameObj
	(
		sceneName_,
		std::make_tuple
		(
			std::get<std::unique_ptr<SceneInitInterface>>(interfaces).get(),
			std::get<std::unique_ptr<SceneRuntimeInterface>>(interfaces).get(),
			std::get<std::unique_ptr<SceneDebugInterface>>(interfaces).get()

		)
	);

	//初期化用インターフェースは不要になるので削除
	DeleteInitInterface();
}

void SceneBehavior::SetSystems(std::string const& sceneName_ , SceneSystems sceneSystems_)
{
	name = sceneName_;
	sceneSystems = sceneSystems_; 

	auto* cameraSystems		= GetSystem<CameraContext::FrontlineSystems>();
	auto* objSystems		= GetSystem<GameObjectContext::FrontlineSystems>();
	auto* modelSystems		= GetSystem<ModelContext::FrontlineSystems>();
	auto* materialSystems	= GetSystem<MaterialContext::FrontlineSystems>();
	auto* inputSystems		= GetSystem<InputContext::FrontlineSystems>();
	auto* sceneSystems		= GetSystem<SceneContext::FrontlineSystems>();
	auto* frameSystems		= GetSystem<FrameContext::FrontlineSystems>();
	auto* audioSystems		= GetSystem<AudioContext::FrontlineSystems>();
	auto* lightSystems		= GetSystem<LightContext::FrontlineSystems>();

#ifdef _DEBUG

	ErrorMessageOutput::Assert::DetectError
	(
		cameraSystems,
		"カメラシステムがぬるです(エンジンのせい)",
		fileName
	);

	ErrorMessageOutput::Assert::DetectError
	(
		modelSystems,
		"モデルシステムがぬるです(エンジンのせい)",
		fileName
	);

	ErrorMessageOutput::Assert::DetectError
	(
		objSystems,
		"オブジェシステムがぬるです(エンジンのせい)",
		fileName
	);

	ErrorMessageOutput::Assert::DetectError
	(
		materialSystems,
		"マテリアルシステムがぬるです(エンジンのせい)",
		fileName
	);

	ErrorMessageOutput::Assert::DetectError
	(
		sceneSystems,
		"シーンシステムがぬるです(エンジンのせい)",
		fileName
	);

	ErrorMessageOutput::Assert::DetectError
	(
		inputSystems,
		"インプットシステムがぬるです(エンジンのせい)",
		fileName
	);

	ErrorMessageOutput::Assert::DetectError
	(
		frameSystems,
		"フレームシステムがぬるです(エンジンのせい)",
		fileName
	);

	ErrorMessageOutput::Assert::DetectError
	(
		audioSystems,
		"オーディオシステムがぬるです(エンジンのせい)",
		fileName
	);

	ErrorMessageOutput::Assert::DetectError
	(
		lightSystems,
		"ライトシステムがぬるです(エンジンのせい)",
		fileName
	);

#endif // _DEBUG


	//シーン出力ようにモデルコンテナのアドレスを格納
	output->modelContainer = modelSystems->WatchModelContainer();
	//同様にライトコンテナも
	output->lightContainer = lightSystems->WatchLightContainer();

	//初期化用のインターフェースの作成
	std::get<std::unique_ptr<SceneInitInterface>>(interfaces) =
	std::make_unique<SceneInitInterface>
	(
		*cameraSystems,
		*modelSystems,
		*objSystems,
		*materialSystems,
		*sceneSystems,
		*lightSystems
	);
	Logger::Log("Instantiate: SceneInitInterface", fileName);

	std::get<std::unique_ptr<SceneRuntimeInterface>>(interfaces) =
	std::make_unique<SceneRuntimeInterface>
	(
		*cameraSystems,
		*objSystems,
		*sceneSystems,
		*inputSystems,
		*frameSystems,
		*audioSystems
	);
	Logger::Log("Instantiate: SceneRuntimeInterface", fileName);

	std::get<std::unique_ptr<SceneDebugInterface>>(interfaces) =
	std::make_unique<SceneDebugInterface>(*sceneSystems);
	Logger::Log("Instantiate: SceneDebugInterface", fileName);

	//全描画対象のマテリアルバッチング用データのアドレスを渡す
	output->materialBatchFormatsPtr = &materialSystems->RefMaterialBatchFormatsArr();

	//InputMappingManagerの初期化。主に、入力マッピングの設定をジェーソンファイルから読み込む
	inputSystems->InitInputMappingManager(sceneName_);

#ifndef NDEBUG

	frameSystems->ToggleStatus<FrameContext::FrontlineSystems::Status::kPause>();

#endif // !NDEBUG

}

void SceneBehavior::SetSceneConfig(std::unique_ptr<SceneConfig>&& sceneConfig_)
{
	sceneConfig = std::move(sceneConfig_);

	output->alwaysUpdateStatic = sceneConfig->alwaysUpdateStatic;
}

void SceneBehavior::CreatePresetCamera()
{

//リリース以外はデバッグカメラを生成しておく
#ifndef NDEBUG
	//各シーンに1つは存在するデバッグカメラを作成
	//Mainソケットに接続しておく
	CreateCamera<StructuredBufferCameraData::SocketTag::kMain, DefaultDebugCamera>("DefaultDebug");

#endif // !NDEBUG
}

void SceneBehavior::ResetAllTransformFrameFlags()
{
	//トランスフォームの更新フラグをリセットする
	
	//まずはdynamicに分類されている者どもから
	//ゲームオブジェクトはそもそもDynamic_Static存在しない
	GetSystem<GameObjectContext::FrontlineSystems>()->ResetObjTransformFrameFlag();
	
	auto* modelSystems = GetSystem<ModelContext::FrontlineSystems>();
	modelSystems->ResetModelTransformFrameFlag<Model::MeshUpdateType::kDynamic>();

	//オブジェ配置シーンのように静的オブジェクトを常に更新したい場合があるので分岐
	if (!sceneConfig->alwaysUpdateStatic)
	{
		if (output->leftStaticBatchingCnt == (UINT)NumBuffer::kDoubleBuffer)
		{
			modelSystems->ResetModelTransformFrameFlag<Model::MeshUpdateType::kStatic>();
		}
	}
	else
	{
		modelSystems->ResetModelTransformFrameFlag<Model::MeshUpdateType::kStatic>();
	}
}

void SceneBehavior::UpdateTransform()
{
	auto* modelSystems = GetSystem<ModelContext::FrontlineSystems>();

	//ダイナミックに分類されているものたちの更新処理を呼ぶ
	modelSystems->UpdateModelTransform<Model::MeshUpdateType::kDynamic>();

	//スタティックに分類されている者たちの更新処理
	if (!sceneConfig->alwaysUpdateStatic)
	{
		if (output->leftStaticBatchingCnt == (UINT)NumBuffer::kDoubleBuffer)
		{
			modelSystems->UpdateModelTransform<Model::MeshUpdateType::kStatic>();
		}
	}
	else
	{
		modelSystems->UpdateModelTransform<Model::MeshUpdateType::kStatic>();
	}
}

std::string const& SceneBehavior::WatchSceneName()const
{
	return name;
}

void SceneBehavior::Reset()
{
	auto& runtimeInterface = *std::get<std::unique_ptr<SceneRuntimeInterface>>(interfaces);

	//全てのゲームオブジェクトのリセットを呼ぶ
	GetSystem<GameObjectContext::FrontlineSystems>()->ResetObjController
	(
		runtimeInterface
	);

	//全てのカメラのリセットを呼ぶ
	GetSystem<CameraContext::FrontlineSystems>()->ResetAllCamera
	(
		runtimeInterface
	);

	//frameContext側のリセットを呼ぶ
	GetSystem<FrameContext::FrontlineSystems>()->Reset();

}