#pragma once


//計算によく使いそうな定数
namespace MathConstants
{
	constexpr float kPi = 3.141592653589f;
	constexpr float kInv_Pi = 1.0f / kPi;
	constexpr float kRadian = 180.0f * kInv_Pi;
	constexpr float kInv_Radian = 1.0f / kRadian;

	constexpr float kHalf = 0.5f;
	constexpr float kQuarter = 0.25f;
	constexpr float kQuarterQuarter = 0.125f;
	constexpr float kInv_255 = 1.0f / 255.0f;
	constexpr float kInv_100 = 0.01f;
	constexpr float kInv_10 = 0.1f;

}