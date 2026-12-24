#include "PreCompileHeader.h"
#include "DefaultDebugCamera.h"
#include "CameraSpecification.h"


DefaultDebugCamera::DefaultDebugCamera(InstantiateLicence licence_) 
	:CameraBehavior(licence_)
{
	sphericalCoords.radius = kSphericalRad;
	sphericalCoords.azimuthY = kAzimuthY;
	sphericalCoords.polarY = kPolarY;
	RefTransform().RotationInterpolationCoe(kRotateInterpolationCoe);
}

void DefaultDebugCamera::Update(SceneRuntimeInterface& runtimeInterface_)
{
	Maniplate(runtimeInterface_);
}

void DefaultDebugCamera::Debug(SceneDebugInterface& debugInterface_)
{
	auto& imguiInterface = debugInterface_.RefSystem<SceneDebugInterface::SystemTag::kImgui>();
}

void DefaultDebugCamera::Reset(SceneRuntimeInterface& runtimeInterface_)
{

}

void DefaultDebugCamera::Maniplate(SceneRuntimeInterface& runtimeInterface_)
{
	auto& input = runtimeInterface_.RefSystem<SceneRuntimeInterface::SystemTag::kInput>();
	auto& frame = runtimeInterface_.RefSystem<SceneRuntimeInterface::SystemTag::kFrame>();
	auto& trans = RefTransform();

	float deltaTime = frame.WatchDeltaTime();
	float const rotateSpeed =  kRotateSpeed * deltaTime;

	if (input.Action("DC_L"))
	{
		sphericalCoords.azimuthY += rotateSpeed;
	}
	if (input.Action("DC_R"))
	{
		sphericalCoords.azimuthY -= rotateSpeed;
	}
	if (input.Action("DC_D"))
	{
		sphericalCoords.polarY += rotateSpeed;
	}
	if (input.Action("DC_U"))
	{
		sphericalCoords.polarY -= rotateSpeed;
	}

	if (input.Action("DC_F"))
	{

	}
	if (input.Action("DC_B"))
	{

	}

	Vector3 cartesianCoord = sphericalCoords.ToCartesian();
	trans.TranslatePosition(cartesianCoord);
	
	Vector3 lookDir = (sphericalCoords.center - cartesianCoord).GetNormalize();
	trans.LookAt(lookDir);

}
