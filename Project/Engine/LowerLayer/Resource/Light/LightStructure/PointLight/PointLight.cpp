#include "PreCompileHeader.h"
#include "PointLight.h"

PointLight::PointLight(Local_CreateLicence licence_)
:LightBehavior(licence_)
{

}

void PointLight::ChangeWorldPos(Vector3 const& dst_)
{
	lightParam.worldPos = dst_;
}

void PointLight::ChangeColor(Vector3 const& dst_)
{
	lightParam.color = dst_;
}

void PointLight::ChangeIntensity(float dst_)
{
	lightParam.intensity = dst_;
}

void PointLight::ChangeIsActive(bool dst_)
{
	lightParam.isActive = dst_;
}

void PointLight::ChangeRadius(float dst_)
{
	lightParam.radius = dst_;
}
