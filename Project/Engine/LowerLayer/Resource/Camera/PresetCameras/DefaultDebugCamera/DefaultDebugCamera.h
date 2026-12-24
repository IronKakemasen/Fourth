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

	//移動、回転
	void Maniplate(SceneRuntimeInterface& runtimeInterface_);

	//球面座標系のパラメーター
	SphericalCoords sphericalCoords;

	static constexpr float kSphericalRad = 7.5f;
	static constexpr float kAzimuthY = 0.0f;
	static constexpr float kPolarY = 45.0f * MathConstants::kInv_Radian;
	static constexpr float kRotateSpeed = 2.5f;
	static constexpr float kRotateInterpolationCoe = 0.1f;

};

