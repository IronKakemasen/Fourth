#include "PreCompileHeader.h"
#include "DirectionalLight.h"


DirectionalLight::DirectionalLight(Local_CreateLicence licence_)
	:LightBehavior(licence_)
{

}

void DirectionalLight::ChangeDir(Vector3 const& dst_)
{
	lightParam.dir = dst_;
}

void DirectionalLight::ChangeColor(Vector3 const& dst_)
{
	lightParam.color = dst_;
}

void DirectionalLight::ChangeIntensity(float dst_)
{
	lightParam.intensity = dst_;
}

void DirectionalLight::ChangeIsActive(bool dst_)
{
	lightParam.isActive = dst_;
}
