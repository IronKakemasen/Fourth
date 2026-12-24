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
	ChangeMode(runtimeInterface_);

	if(type == Type::kSpherical) Maniplate<Type::kSpherical>(runtimeInterface_);
	else Maniplate<Type::kFree>(runtimeInterface_);
}

void DefaultDebugCamera::Debug(SceneDebugInterface& debugInterface_)
{
	auto& imguiInterface = debugInterface_.RefSystem<SceneDebugInterface::SystemTag::kImgui>();
}

void DefaultDebugCamera::Reset(SceneRuntimeInterface& runtimeInterface_)
{

}

void DefaultDebugCamera::ChangeMode(SceneRuntimeInterface& runtimeInterface_)
{
	auto& input = runtimeInterface_.RefSystem<SceneRuntimeInterface::SystemTag::kInput>();

	if (input.Action("DC_C"))
	{
		type = Type(!bool(type));
		dstLook = RefTransform().WatchLookDir();
	}
}


template<>
void DefaultDebugCamera::Maniplate<DefaultDebugCamera::Type::kFree>(SceneRuntimeInterface& runtimeInterface_)
{
	auto& input = runtimeInterface_.RefSystem<SceneRuntimeInterface::SystemTag::kInput>();
	auto& frame = runtimeInterface_.RefSystem<SceneRuntimeInterface::SystemTag::kFrame>();
	auto& trans = RefTransform();

	float deltaTime = frame.WatchDeltaTime();
	float const rotateSpeed = kRotateSpeed * deltaTime;

	//横
	if (input.Action("DC_L"))
	{
		dstLook.data.x -= rotateSpeed;
	}
	else if (input.Action("DC_R"))
	{
		dstLook.data.x += rotateSpeed;
	}

	//縦
	if (input.Action("DC_D"))
	{
		dstLook.data.y -= rotateSpeed;
	}
	else if (input.Action("DC_U"))
	{
		dstLook.data.y += rotateSpeed;
	}

	trans.LookAt(dstLook);

	////奥方向
	//if (input.Action("DC_F"))
	//{
	//	sphericalCoords.radius += radiusChangeSpeed;
	//}
	//else if (input.Action("DC_B"))
	//{
	//	sphericalCoords.radius -= radiusChangeSpeed;
	//}

}

template<>
void DefaultDebugCamera::Maniplate<DefaultDebugCamera::Type::kSpherical>(SceneRuntimeInterface& runtimeInterface_)
{
	auto& input = runtimeInterface_.RefSystem<SceneRuntimeInterface::SystemTag::kInput>();
	auto& frame = runtimeInterface_.RefSystem<SceneRuntimeInterface::SystemTag::kFrame>();
	auto& trans = RefTransform();

	float deltaTime = frame.WatchDeltaTime();
	float const rotateSpeed =  kRotateSpeed * deltaTime;
	float const radiusChangeSpeed = kRadiusChangeSpeed * deltaTime;

	//横
	if (input.Action("DC_L"))
	{
		sphericalCoords.azimuthY += rotateSpeed;
	}
	else if (input.Action("DC_R"))
	{
		sphericalCoords.azimuthY -= rotateSpeed;
	}

	Logger::ConsoleLog<Logger::kSystemLike>(std::to_string(sphericalCoords.azimuthY));

	//縦
	if (input.Action("DC_D"))
	{
		sphericalCoords.polarY += rotateSpeed;
	}
	else if (input.Action("DC_U"))
	{
		sphericalCoords.polarY -= rotateSpeed;
	}

	//奥方向
	if (input.Action("DC_F"))
	{
		sphericalCoords.radius += radiusChangeSpeed;
	}
	else if (input.Action("DC_B"))
	{
		sphericalCoords.radius -= radiusChangeSpeed;
	}

	//デカルト座標へ変換
	Vector3 cartesianCoord = sphericalCoords.ToCartesian();
	trans.TranslatePosition(cartesianCoord);
	
	//中心を見るように
	Vector3 lookDir = (sphericalCoords.center - cartesianCoord).GetNormalize();
	trans.LookAt(lookDir);

}
