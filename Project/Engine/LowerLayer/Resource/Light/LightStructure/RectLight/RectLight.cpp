#include "PreCompileHeader.h"
#include "RectLight.h"


//外部
#include "ImGuiInterface.h"

RectLight::RectLight(Local_CreateLicence licence_)
	:LightBehavior(licence_)
{

}

void RectLight::ChangeWorldPos(const Vector3& worldPos)
{
	lightParam.worldPos = worldPos;
}

void RectLight::ChangeRotationDeg(const Vector3& rotationDeg)
{
	lightParam.rotationDeg = rotationDeg;
}

void RectLight::ChangeColor(const Vector3& color)
{
	lightParam.color = color;
}

void RectLight::ChangeIntensity(float intensity)
{
	lightParam.intensity = intensity;
}

void RectLight::ChangeRadius(float radius)
{
	lightParam.radius = radius;
}

void RectLight::ChangeWidth(float width)
{
	lightParam.width = width;
}

void RectLight::ChangeHeight(float height)
{
	lightParam.height = height;
}

void RectLight::ChangeIsActive(bool isActive)
{
	lightParam.isActive = isActive;
}

void RectLight::Debug()
{
	ImGuiInterface::Checkbox("IsActive", lightParam.isActive);
	ImGuiInterface::DragVector3("WorldPos", lightParam.worldPos, 0.025f);
	ImGuiInterface::DragVector3("RotationDeg", lightParam.rotationDeg, 0.1f);
	ImGuiInterface::ColorEdit3("Color", lightParam.color);
	ImGuiInterface::Slider("Intensity", lightParam.intensity, 0.0f, 1000.0f);
	ImGuiInterface::Slider("Radius", lightParam.radius, 0.0f, 1000.0f);
	ImGuiInterface::Slider("Width", lightParam.width, 0.0f, 100.0f);
	ImGuiInterface::Slider("Height", lightParam.height, 0.0f, 100.0f);
}

bool RectLight::IsActive()const
{
	return lightParam.isActive;
}


