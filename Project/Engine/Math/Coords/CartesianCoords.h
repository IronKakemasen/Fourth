#pragma once
#include "../Vector/Vector3.h"

namespace CartesianCoords
{
	//向いている方向とy軸をもとにローカルx軸を計算
	[[nodiscard]] inline Vector3 CalcLocalXAxis(Vector3 const& LookDir_)
	{
		static const Vector3 kUp = { 0.0f,1.0f,0.0f };

		return kUp.GetCross(LookDir_).GetNormalized();
	}


};