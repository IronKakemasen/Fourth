#include "PreCompileHeader.h"
#include "DefaultDebugCamera.h"
#include "CameraSpecification.h"

#include "Coords/CartesianCoords.h"

DefaultDebugCamera::DefaultDebugCamera(InstantiateLicence licence_) 
	:CameraBehavior(licence_)
{
	ResetSphericalCoords();
	RefTransform().RotationInterpolationCoe(kRotateInterpolationCoe);
}

void DefaultDebugCamera::Update(SceneRuntimeInterface& runtimeInterface_)
{
	ChangeMode(runtimeInterface_);

	if(mode == Mode::kSpherical) Maniplate<Mode::kSpherical>(runtimeInterface_);
	else Maniplate<Mode::kFree>(runtimeInterface_);
}

void DefaultDebugCamera::Debug(SceneDebugInterface& debugInterface_)
{
	auto& imguiInterface = debugInterface_.RefSystem<SceneDebugInterface::SystemTag::kImgui>();
	static std::string description =
		"Cntl + Arrow Keys: Rotate\nCntl + Z/X Keys: Move Back And Forward\nCntl + C: Change Mode";

	imguiInterface.Text("Current Mode: ");
	imguiInterface.SameLine();
	if (mode == Mode::kFree)imguiInterface.Text("Free");
	else imguiInterface.Text("Spherical");


	imguiInterface.Text(description.c_str());

}

void DefaultDebugCamera::Reset(SceneRuntimeInterface& runtimeInterface_)
{
	ResetSphericalCoords();

	auto& trans = RefTransform();
	trans.RotationInterpolationCoe(kRotateInterpolationCoe);
	mode = Mode::kSpherical;

}

void DefaultDebugCamera::ChangeMode(SceneRuntimeInterface& runtimeInterface_)
{
	auto& input = runtimeInterface_.RefSystem<SceneRuntimeInterface::SystemTag::kInput>();

	//カメラのモード切替
	if (input.Action("DC_C"))
	{
		mode = Mode(!bool(mode));

		//中心座標を視線方向と-y軸方向の間にする
		auto& trans = RefTransform();
		Vector3 centerVec = (trans.WatchLookDir() + Vector3{ 0,-1,0 }).GetNormalized();

		sphericalCoords.CalcSpherical(trans.WatchPos(), trans.WatchPos() + centerVec * kSphericalRad);
	}
}


template<>
void DefaultDebugCamera::Maniplate<DefaultDebugCamera::Mode::kFree>(SceneRuntimeInterface& runtimeInterface_)
{
	auto& input = runtimeInterface_.RefSystem<SceneRuntimeInterface::SystemTag::kInput>();
	auto& frame = runtimeInterface_.RefSystem<SceneRuntimeInterface::SystemTag::kFrame>();
	auto& trans = RefTransform();

	float const deltaTime = frame.WatchDeltaTime();
	float const rotateSpeed = kRotateSpeed * deltaTime;
	float const moveSpeed = kMoveSpeed * deltaTime;

	//計算用
	Vector3 lookDirBuf{};
	Vector3 const curLookDir = RefTransform().WatchLookDir().GetNormalized();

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

	Vector3 lookDirResult = curLookDir + lookDirBuf.GetNormalized() * rotateSpeed;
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
void DefaultDebugCamera::Maniplate<DefaultDebugCamera::Mode::kSpherical>(SceneRuntimeInterface& runtimeInterface_)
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
	Vector3 lookDir = (sphericalCoords.center - cartesianCoord).GetNormalized();
	trans.LookAt(lookDir);

}

void DefaultDebugCamera::ResetSphericalCoords()
{
	sphericalCoords.radius = kSphericalRad;
	sphericalCoords.azimuthY = kAzimuthY;
	sphericalCoords.polarY = kPolarY;
}
