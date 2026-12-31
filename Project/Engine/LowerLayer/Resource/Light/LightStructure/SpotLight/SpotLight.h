#pragma once
#include "../LightBehavior.h"


class SpotLight : public LightBehavior<Light::Type::kSpotLight>
{
	friend class LightManipulator;
	friend class LightContext;

public:

	SpotLight(Local_CreateLicence licence_);

	void ChangeWorldPos(const Vector3& worldPos);
	void ChangeDir(const Vector3& dir);
	void ChangeColor(const Vector3& color);
	void ChangeIntensity(float intensity);
	void ChangeRadius(float radius);
	void ChangeInnerAngleDeg(float innerAngleDeg);
	void ChangeOuterAngleDeg(float outerAngleDeg);
	void ChangeIsActive(bool isActive);

private:
	virtual void Debug()override;
	virtual bool IsActive()const override;

};
