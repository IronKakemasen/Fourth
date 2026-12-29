#include "PreCompileHeader.h"
#include "DefaultDebugCamera.h"
#include "CameraSpecification.h"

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

		auto& trans = RefTransform();
		Vector3 const& cameraPos = trans.WatchPos();
		Vector3 forward = trans.CalcForward();

		//現在の視線方向上に中心を設定
		Vector3 centerPos = cameraPos + forward * kSphericalRad;

		//追加回転をリセット
		trans.ChangeRotation({ 0.0f, 0.0f, 0.0f });

		//球面座標を逆算
		sphericalCoords.CalcSpherical(cameraPos, centerPos);
	}
}


template<>
void DefaultDebugCamera::Maniplate<DefaultDebugCamera::Mode::kFree>(SceneRuntimeInterface& runtimeInterface_)
{
	auto& input = runtimeInterface_.RefSystem<SceneRuntimeInterface::SystemTag::kInput>();
	auto& frame = runtimeInterface_.RefSystem<SceneRuntimeInterface::SystemTag::kFrame>();
	auto& trans = RefTransform();

	float const deltaTime = frame.WatchDeltaTime();
	float const rotateSpeed = kFreeModeRotateSpeed * deltaTime;
	float const moveSpeed = kMoveSpeed * deltaTime;

	//計算用
	Vector3 dstRotation = RefTransform().WatchRotation();
	
	//横
	if (input.Action("DC_L"))
	{
		dstRotation.data.y -= rotateSpeed;
	}
	else if (input.Action("DC_R"))
	{
		dstRotation.data.y += rotateSpeed;
	}

	//縦
	if (input.Action("DC_D"))
	{
		dstRotation.data.x += rotateSpeed;
	}
	else if (input.Action("DC_U"))
	{
		dstRotation.data.x -= rotateSpeed;
	}

	trans.ChangeRotation(dstRotation);

	//前後に進む
	if (input.Action("DC_F"))
	{
		trans.TranslatePosition(trans.WatchPos() + trans.CalcForward() * moveSpeed);
	}
	else if (input.Action("DC_B"))
	{
		trans.TranslatePosition(trans.WatchPos() - trans.CalcForward() * moveSpeed);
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
