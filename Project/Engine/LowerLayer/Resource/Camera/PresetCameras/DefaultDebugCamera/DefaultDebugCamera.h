#pragma once
#include "../../CameraStructure/CameraBehavior.h"


#include "../../../../../Math/Coords/SphericalCoords.h"

class DefaultDebugCamera :public CameraBehavior
{
public:

	DefaultDebugCamera(InstantiateLicence licence_);

	//お好きなように更新処理をどうぞ
	virtual void Update(SceneRuntimeInterface& runtimeInterface_)override;
	//ここで書いたデバッグUIはインスペクターウィンドウで表示される
	virtual void Debug(SceneDebugInterface& debugInterface_)override;
	//カメラのリセット。シーン切り替えの時などに呼ばれます
	virtual void Reset(SceneRuntimeInterface& runtimeInterface_)override;

private:

	enum class Mode
	{
		kSpherical,
		kFree
	};

	//移動、回転
	template<Mode mode>
	void Maniplate(SceneRuntimeInterface& runtimeInterface_);
	//モード切替
	void ChangeMode(SceneRuntimeInterface& runtimeInterface_);
	//sphericalCoordsを初期値でリセット
	void ResetSphericalCoords();

	Mode mode = Mode::kSpherical;

	//球面座標系のパラメーター
	SphericalCoords sphericalCoords;

	static constexpr float kSphericalRad = 7.5f;
	static constexpr float kAzimuthY = -180.0f * MathConstants::kInv_Radian;
	static constexpr float kPolarY = 75.0f * MathConstants::kInv_Radian;
	static constexpr float kRotateSpeed = 3.5f;
	static constexpr float kFreeModeRotateSpeed = MathConstants::kPi * 0.5f;
	static constexpr float kRadiusChangeSpeed = 9.5f;
	static constexpr float kRotateInterpolationCoe = 1.0f;
	static constexpr float kMoveSpeed = 5.0f;

};

template<>
void DefaultDebugCamera::Maniplate<DefaultDebugCamera::Mode::kSpherical>(SceneRuntimeInterface& runtimeInterface_);
template<>
void DefaultDebugCamera::Maniplate<DefaultDebugCamera::Mode::kFree>(SceneRuntimeInterface& runtimeInterface_);
