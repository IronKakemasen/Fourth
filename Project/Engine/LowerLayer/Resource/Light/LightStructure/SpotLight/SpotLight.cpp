#include "PreCompileHeader.h"
#include "SpotLight.h"


//外部
#include "ImGuiInterface.h"

SpotLight::SpotLight(Local_CreateLicence licence_)
	:LightBehavior(licence_)
{

}

void SpotLight::ChangeWorldPos(const Vector3& worldPos)
{
	lightParam.worldPos = worldPos;
}

void SpotLight::ChangeDir(const Vector3& dir)
{
	lightParam.dir = dir;
}

void SpotLight::ChangeColor(const Vector3& color)
{
	lightParam.color = color;
}

void SpotLight::ChangeIntensity(float intensity)
{
	lightParam.intensity = intensity;
}

void SpotLight::ChangeRadius(float radius)
{
	lightParam.radius = radius;
}

void SpotLight::ChangeInnerAngleDeg(float innerAngleDeg)
{
	lightParam.innerAngleDeg = innerAngleDeg;
}

void SpotLight::ChangeOuterAngleDeg(float outerAngleDeg)
{
	lightParam.outerAngleDeg = outerAngleDeg;
}

void SpotLight::ChangeIsActive(bool isActive)
{
	lightParam.isActive = isActive;
}

void SpotLight::Debug()
{
	ImGuiInterface::Checkbox("IsActive", lightParam.isActive);
	ImGuiInterface::DragVector3("WorldPos", lightParam.worldPos, 0.025f);
	ImGuiInterface::DragVector3("Dir", lightParam.dir, 0.01f);
	ImGuiInterface::ColorEdit3("Color", lightParam.color);
	ImGuiInterface::Slider("Intensity", lightParam.intensity, 0.0f, 1000.0f);
	ImGuiInterface::Slider("Radius", lightParam.radius, 0.0f, 1000.0f);
	ImGuiInterface::Slider("InnerAngleDeg", lightParam.innerAngleDeg, 0.0f, 90.0f);
	ImGuiInterface::Slider("OuterAngleDeg", lightParam.outerAngleDeg, 0.0f, 90.0f);
}

bool SpotLight::IsActive()const
{
	return lightParam.isActive;
}
