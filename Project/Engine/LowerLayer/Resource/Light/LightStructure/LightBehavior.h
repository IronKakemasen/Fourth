#pragma once
#include "../../../../../Assets/Shared/StructuredBufferLightData.h"


class LightContext;

struct Local_CreateLicence
{
private:
	friend class LightContext;
	explicit Local_CreateLicence() = default;
};

template<Light::Type type>
class LightBehavior
{
	//インターフェースを汚染させないため
	friend class LightContext;
	using LightParam = Light::LightTypeTraits<type>::LightClassCPU;

public:

	LightBehavior(Local_CreateLicence licence_) {};
	virtual ~LightBehavior() = default;

private:

	//バッチングのときに
	LightParam const& WatchParam()const { return lightParam; }

	//ライト固有のパラメーター
	LightParam lightParam;

};


