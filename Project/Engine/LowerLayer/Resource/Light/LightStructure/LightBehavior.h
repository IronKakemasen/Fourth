#pragma once
#include "../../../../../Assets/Shared/StructuredBufferLightData.h"


class LightContext;
class LightManipulator;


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
	friend class LightManipulator;

	using LightParam = Light::LightTypeTraits<type>::LightClassCPU;

public:

	LightBehavior(Local_CreateLicence licence_) {};
	virtual ~LightBehavior() = default;

protected:

	//ライト固有のパラメーター
	LightParam lightParam;

private:

	//バッチングのときに
	LightParam const& WatchParam()const { return lightParam; }
};


