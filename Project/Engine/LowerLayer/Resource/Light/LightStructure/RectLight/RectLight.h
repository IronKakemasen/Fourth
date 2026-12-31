#pragma once
#include "../LightBehavior.h"



class RectLight : public LightBehavior<Light::Type::kRectLight>
{
	friend class LightManipulator;
	friend class LightContext;

public:

	RectLight(Local_CreateLicence licence_);

	void ChangeWorldPos(const Vector3& worldPos);
	void ChangeRotationDeg(const Vector3& rotationDeg);
	void ChangeColor(const Vector3& color);
	void ChangeIntensity(float intensity);
	void ChangeRadius(float radius);
	void ChangeWidth(float width);
	void ChangeHeight(float height);
	void ChangeIsActive(bool isActive);

private:
	virtual void Debug()override;
	virtual bool IsActive()const override;

};
