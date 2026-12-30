#pragma once
#include "../LightBehavior.h"



class RectLight : public LightBehavior<Light::Type::kRectLight>
{
	friend class LightManipulator;
	friend class LightContext;

public:

	RectLight(Local_CreateLicence licence_);


private:
	virtual void Debug()override;

};
