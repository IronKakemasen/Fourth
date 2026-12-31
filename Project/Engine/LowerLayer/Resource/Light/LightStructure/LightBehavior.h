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

class LightInterface 
{
public:

	virtual bool IsActive()const = 0;
	virtual void Debug() = 0;

	virtual ~LightInterface() = default;

};

template<Light::Type type>
class LightBehavior:public LightInterface
{

	using LightParam = Light::LightTypeTraits<type>::LightClassCPU;

public:

	LightBehavior(Local_CreateLicence licence_) {};
	virtual ~LightBehavior() = default;

protected:

	//インターフェースを汚染させないため
	friend class LightContext;

	//ライト固有のパラメーター
	LightParam lightParam;

private:

	//バッチングのときに
	LightParam const& WatchParam()const { return lightParam; }
};


