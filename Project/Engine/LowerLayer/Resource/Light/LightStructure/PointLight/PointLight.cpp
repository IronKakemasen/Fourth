#include "PreCompileHeader.h"
#include "PointLight.h"


//外部
#include "ImGuiInterface.h"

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

void PointLight::Debug()
{
	ImGuiInterface::Checkbox("IsActive", lightParam.isActive);
	ImGuiInterface::DragVector3("WorldPos", lightParam.worldPos , 0.025f);
	ImGuiInterface::ColorEdit3("Color", lightParam.color);
	ImGuiInterface::Slider("Intensity", lightParam.intensity, 0.0f, 1000.0f);
	ImGuiInterface::Slider("Radius", lightParam.radius, 0.0f, 1000.0f);
}

bool PointLight::IsActive()const
{
	return lightParam.isActive;
}




