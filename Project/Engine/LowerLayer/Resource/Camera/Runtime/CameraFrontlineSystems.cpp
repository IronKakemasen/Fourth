#include "PreCompileHeader.h"
#include "CameraFrontlineSystems.h"
#include "CameraLibrary/CameraLibrary.h"
#include "CameraController/CameraController.h"
#include "../CameraCreator/CameraCreator.h"


namespace
{
	auto const fileName = "CameraFrontlineSystems.cpp";
}

CameraContext::FrontlineSystems::FrontlineSystems(NexusFieldProof proof_, CameraCreator& cameraCreator_)
	:cameraCreator(cameraCreator_)
{
	cameraLibrary = std::make_unique<CameraLibrary>(proof_);
	cameraController = std::make_unique<CameraController>(proof_);
}

CameraContext::FrontlineSystems::~FrontlineSystems()
{

}

void CameraContext::FrontlineSystems::ImportCamera(std::unique_ptr<CameraBehavior>&& camera_, std::string const& name_)
{
	cameraLibrary->Import(std::move(camera_), name_);
}

std::unordered_map<StructuredBufferCameraData::SocketTag, CameraBehavior*>* CameraContext::FrontlineSystems::UpdateCameraController
(
	SceneRuntimeInterface& runtimeInterface_,
	SceneDebugInterface& debugInterface_,
	DebugContextDiplomat& debugContextDiplomat_
)
{
	return cameraController->RunSockedCamera(*cameraLibrary, runtimeInterface_, debugInterface_,debugContextDiplomat_);
}

template<StructuredBufferCameraData::SocketTag socket>
void CameraContext::FrontlineSystems::Connect(std::string const& name_)
{
	StructuredBufferCameraData::CheckAvailable<socket>();

	auto* dstCamera = FindCamera(name_);

	cameraController->Connect<socket>(dstCamera);
}

void CameraContext::FrontlineSystems::ResetAllCamera(SceneRuntimeInterface& runtimeInterface_)
{
	cameraController->ResetAllCamera(*cameraLibrary, runtimeInterface_);
}

CameraBehavior* CameraContext::FrontlineSystems::FindCamera(std::string const& name_)
{
	return PullCamera(name_);
}

CameraBehavior* CameraContext::FrontlineSystems::PullCamera(std::string const& name_)
{
	auto* camera = cameraLibrary->Export(name_);

	ErrorMessageOutput::Assert::DetectError
	(
		camera,
		"検索したカメラ: " + name_ + "が存在しません",
		fileName
	);

	return camera;
}


template<StructuredBufferCameraData::SocketTag to>
CameraBehavior* CameraContext::FrontlineSystems::AccessSocketedCamera()
{
	StructuredBufferCameraData::CheckAvailable<to>();

	//指定ソケットになにも接続されていないケースがあるので、nullケースでは止めない
	return cameraController->AccessCamera<to>();
}


template
void CameraContext::FrontlineSystems::Connect<StructuredBufferCameraData::SocketTag::kMain>
(std::string const& name_);

template
CameraBehavior* CameraContext::FrontlineSystems::AccessSocketedCamera<StructuredBufferCameraData::SocketTag::kMain>();

