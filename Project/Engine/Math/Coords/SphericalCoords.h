#pragma once
#include "../Vector/Vector3.h"
#include "../Vector/Vector2.h"


struct SphericalCoords
{
	//デカルト座標系へ変換
	//polarY_(0 ～ π) , radius_( >= 0)
	[[nodiscard]] inline Vector3 ToCartesian()
	{
		//0とπにならんための微小値
		constexpr float kPolarAngleLimit = 1.0f * MathConstants::kInv_Radian;
		constexpr float kRadMin = 0.2f;

		polarY = Comparison::Clamp(polarY, kPolarAngleLimit, MathConstants::kPi - kPolarAngleLimit);
		radius = Comparison::Max(radius, kRadMin);

		//xz平面への投影距離
		float horizontalRadius = sinf(polarY) * radius;

		return center + 
		Vector3
		{
			sinf(azimuthY) * horizontalRadius,
			cosf(polarY) * radius,
			cosf(azimuthY) * horizontalRadius
		};
	}

	//デカルト座標からcenterを中心座標とした方位角と極角を計算する
	void CalcSpherical(const Vector3& position_, Vector3 center_ = {})
	{
		if (center_.LengthSq() > 0.0f) center = center_;

		Vector3 direction = position_ - center;

		radius = direction.Getlength();

		azimuthY = std::atan2(direction.data.x, direction.data.z);

		polarY = std::atan2
		(
			std::sqrt
			(
				direction.data.x * direction.data.x +
				direction.data.z * direction.data.z
			),
			direction.data.y
		);
	}

	//中心座標
	Vector3 center{};
	//Y軸を回転軸とした、XZ平面上の回転角（方位角）
	float azimuthY{};
	//+Z方向を0とし、+X方向に向かって正の角度が増加
	float polarY{};
	float radius{};
};
