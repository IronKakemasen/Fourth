#include "PreCompileHeader.h"
#include "DefaultDebugCamera.h"
#include "CameraSpecification.h"

#include "Coords/CartesianCoords.h"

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
	static std::string description =
		"Cntl + Arrow Keys: Rotate\nCntl + Z/X Keys: Move Back And Forward\nCntl + C: Change Mode";

	imguiInterface.Text("Current Mode: ");
	imguiInterface.SameLine();
	if (type == Type::kFree)imguiInterface.Text("Free");
	else imguiInterface.Text("Spherical");


	imguiInterface.Text(description.c_str());

}

void DefaultDebugCamera::Reset(SceneRuntimeInterface& runtimeInterface_)
{
	sphericalCoords.radius = kSphericalRad;
	sphericalCoords.azimuthY = kAzimuthY;
	sphericalCoords.polarY = kPolarY;
	
	auto& trans = RefTransform();
	trans.RotationInterpolationCoe(kRotateInterpolationCoe);
	type = Type::kSpherical;

}

void DefaultDebugCamera::ChangeMode(SceneRuntimeInterface& runtimeInterface_)
{
	auto& input = runtimeInterface_.RefSystem<SceneRuntimeInterface::SystemTag::kInput>();

	if (input.Action("DC_C"))
	{
		type = Type(!bool(type));
	}
}


template<>
void DefaultDebugCamera::Maniplate<DefaultDebugCamera::Type::kFree>(SceneRuntimeInterface& runtimeInterface_)
{
	auto& input = runtimeInterface_.RefSystem<SceneRuntimeInterface::SystemTag::kInput>();
	auto& frame = runtimeInterface_.RefSystem<SceneRuntimeInterface::SystemTag::kFrame>();
	auto& trans = RefTransform();

	float const deltaTime = frame.WatchDeltaTime();
	float const rotateSpeed = kRotateSpeed * deltaTime;
	float const moveSpeed = kMoveSpeed * deltaTime;

	//計算用
	Vector3 lookDirBuf{};
	Vector3 const curLookDir = RefTransform().WatchLookDir().GetNormalize();

	auto const rightDir = CartesianCoords::CalcLocalXAxis(curLookDir);
	
	//横
	if (input.Action("DC_L"))
	{
		lookDirBuf -= rightDir;
	}
	else if (input.Action("DC_R"))
	{
		lookDirBuf += rightDir;
	}

	//縦
	if (input.Action("DC_D"))
	{
		lookDirBuf -= Vector3{0.0f, 1.0f, 0.0f};
	}
	else if (input.Action("DC_U"))
	{
		lookDirBuf += Vector3{ 0.0f, 1.0f, 0.0f };
	}

	Vector3 lookDirResult = curLookDir + lookDirBuf.GetNormalize() * rotateSpeed;
	trans.LookAt(lookDirResult);

	//前後に進む
	if (input.Action("DC_F"))
	{
		trans.TranslatePosition(trans.WatchPos() + curLookDir * moveSpeed);		
	}
	else if (input.Action("DC_B"))
	{
		trans.TranslatePosition(trans.WatchPos() - curLookDir * moveSpeed);
	}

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
