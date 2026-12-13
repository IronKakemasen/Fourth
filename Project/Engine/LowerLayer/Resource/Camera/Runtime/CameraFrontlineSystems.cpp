#include "PreCompileHeader.h"
#include "CameraFrontlineSystems.h"
#include "CameraLibrary/CameraLibrary.h"
#include "CameraController/CameraController.h"
#include "../CameraCreator/CameraCreator.h"

CameraContext::FrontlineSystems::FrontlineSystems(NexusFieldProof proof_, CameraCreator& cameraCreator_)
	:cameraCreator(cameraCreator_)
{
	cameraLibrary = std::make_unique<CameraLibrary>(proof_);
	cameraController = std::make_unique<CameraController>(proof_);
}

CameraContext::FrontlineSystems::~FrontlineSystems()
{

}


///+///////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///+///////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///+///////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void CameraContext::FrontlineSystems::ImportCamera(std::unique_ptr<CameraBehavior>&& camera_, std::string const& name_)
{
	cameraLibrary->Import(std::move(camera_), name_);
}
///+///////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///+///////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///+///////////////////////////////////////////////////////////////////////////////////////////////////////////////////
std::unordered_map<StructuredBufferCameraData::SocketTag, CameraBehavior*>* CameraContext::FrontlineSystems::UpdateCameraController
(
	SceneRuntimeInterface& runtimeInterface_,
	SceneDebugInterface& debugInterface_,
	DebugContextDiplomat& debugContextDiplomat_
)
{
	return cameraController->RunSockedCamera(*cameraLibrary, runtimeInterface_, debugInterface_,debugContextDiplomat_);
}
///+///////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///+///////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///+///////////////////////////////////////////////////////////////1////////////////////////////////////////////////////
template<StructuredBufferCameraData::SocketTag socket>
void CameraContext::FrontlineSystems::Connect(std::string const& name_)
{

	auto* dstCamera = cameraLibrary->Export(name_);
#ifdef _DEBUG


	ErrorMessageOutput::Assert::DetectError
	(
		dstCamera,
		name_ + "こんな名前のカメラは登録されていません",
		"CameraFrontlineSystems.cpp"
	);

#endif // _DEBUG

	cameraController->Connect<socket>(dstCamera);
}

void CameraContext::FrontlineSystems::ResetAllCamera(SceneRuntimeInterface& runtimeInterface_)
{
	cameraController->ResetAllCamera(*cameraLibrary, runtimeInterface_);
}



template
void CameraContext::FrontlineSystems::Connect<StructuredBufferCameraData::SocketTag::kMain>(std::string const& name_);

