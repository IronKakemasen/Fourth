#pragma once
#include "../LightBehavior.h"


class SpotLight : public LightBehavior<Light::Type::kSpotLight>
{
	friend class LightManipulator;
	friend class LightContext;

public:

	SpotLight(Local_CreateLicence licence_);


private:
	virtual void Debug()override;

};
