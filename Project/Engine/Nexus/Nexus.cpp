#include "Nexus.h"
///+///////////////////////////////////////////////////////////////////////////////////////////////////////////////////
#include "../LowerLayer/DebugSystem/DebugContext.h"
///+///////////////////////////////////////////////////////////////////////////////////////////////////////////////////
#include "../LowerLayer/Dx12/Device/DeviceContext.h"
#include "../LowerLayer/Dx12/DescriptorHeap/DescriptorHeapContext.h"
#include "../LowerLayer/Dx12/SwapChain/SwapChainContext.h"
#include "../LowerLayer/Dx12/Command/CommandContext.h"
///+///////////////////////////////////////////////////////////////////////////////////////////////////////////////////
#include "../LowerLayer/Resource/Shader/ShaderContext.h"
#include "../LowerLayer/Resource/PSO/PSO_Context.h"
#include "../LowerLayer/Resource/RootSignature/RootSignatureContext.h"
#include "../LowerLayer/Resource/Model/ModelContext.h"
#include "../LowerLayer/Resource/Texture/TextureContext.h"
#include "../LowerLayer/Resource/Camera/CameraContext.h"
#include "../LowerLayer/Resource/Material/MaterialContext.h"
#include "../LowerLayer/Resource/Light/LightContext.h"
///+///////////////////////////////////////////////////////////////////////////////////////////////////////////////////
#include "../LowerLayer/Buffer/BufferContext.h"
///+///////////////////////////////////////////////////////////////////////////////////////////////////////////////////
#include "../LowerLayer/Platform/Audio/AudioContext.h"
#include "../LowerLayer/Platform/Frame/FrameContext.h"
#include "../LowerLayer/Platform/Input/InputContext.h"
#include "../LowerLayer/Platform/Window/WindowContext.h"
///+///////////////////////////////////////////////////////////////////////////////////////////////////////////////////
#include "../MiddleLayer/Render/RenderContext.h"
///+///////////////////////////////////////////////////////////////////////////////////////////////////////////////////
#include "../MiddleLayer/Scene/SceneContext.h"
///+///////////////////////////////////////////////////////////////////////////////////////////////////////////////////
#include "../MiddleLayer/GameObject/GameObjectContext.h"


namespace
{
	std::string const fileName = "Nexus.cpp";
}




Nexus::Nexus(aFourthProof proof_)
{
	Logger::Entry("Nexus: Constructor");

	PrimaryInit();
	
	Logger::End("Nexus: Constructor");
}


Nexus::~Nexus()
{
	Logger::Entry("Nexus: Destructor");


	FinalizeInSequence<FinalizeSequence::kCommandContext>();
	FinalizeInSequence<FinalizeSequence::kImGuiFinalization>();
	FinalizeInSequence<FinalizeSequence::kWindowContext>();

	ErrorMessageOutput::Assert::DetectError(nextFin == FinalizeSequence::kEnd, "終了処理が正常に行われていない可能性がある", fileName);

	Logger::End("Nexus: Destructor");

}

void Nexus::PrimaryInit()
{
	InitializeInSequence<InitSequence::kDebugContext>();
	InitializeInSequence<InitSequence::kDeviceContext>();
	InitializeInSequence<InitSequence::kWindowContext>();
	InitializeInSequence<InitSequence::kInputContext>();
	InitializeInSequence<InitSequence::kAudioContext>();
	InitializeInSequence<InitSequence::kFrameContext>();
	InitializeInSequence<InitSequence::kDescriptorHeapContext>();
	InitializeInSequence<InitSequence::kCommandContext>();
	InitializeInSequence<InitSequence::kBufferContext>();
	InitializeInSequence<InitSequence::kSwapChainContext>();
	InitializeInSequence<InitSequence::kShaderContext>();
	InitializeInSequence<InitSequence::kPSO_Context>();
	InitializeInSequence<InitSequence::kRootSignatureContext>();
	InitializeInSequence<InitSequence::kTextureContext>();
	InitializeInSequence<InitSequence::kMaterialContext>();
	InitializeInSequence<InitSequence::kModelContext>();
	InitializeInSequence<InitSequence::kGameObjectContext>();
	InitializeInSequence<InitSequence::kCameraContext>();
	InitializeInSequence<Nexus::InitSequence::kLightContext>();
	InitializeInSequence<InitSequence::kSceneContext>();

}

//2次初期化
void Nexus::SecondaryInit(aFourthProof proof_)
{
	InitializeInSequence<InitSequence::kInitScenePipeline>();
	InitializeInSequence<InitSequence::kRenderContext>();
	InitializeInSequence<InitSequence::InstantiateImguiDebugger>();
	InitializeInSequence<InitSequence::kUploadAllResources>();
	InitializeInSequence<InitSequence::kKickCommands>();
	InitializeInSequence<InitSequence::kDeleteBufferUploaderCache>();
	InitializeInSequence<InitSequence::kSortOutGlobalConstantBuffers>();
	InitializeInSequence<InitSequence::kDeleteModelDataCache>();
	InitializeInSequence<InitSequence::kWriteMaterialIndexGroupsArrBuffer>();

	ErrorMessageOutput::Assert::DetectError(nextInit == InitSequence::kEnd, "初期化が正常に行われていない可能性がある", fileName);
}


