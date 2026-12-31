#include "PreCompileHeader.h"
#include "DirectionalLight.h"


//外部
#include "ImGuiInterface.h"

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

void DirectionalLight::Debug()
{
	ImGuiInterface::Checkbox("IsActive", lightParam.isActive);
	ImGuiInterface::DragVector3("Direction", lightParam.dir);
	ImGuiInterface::ColorEdit3("Color", lightParam.color);
	ImGuiInterface::Slider("Intensity", lightParam.intensity, 0.0f, 1000.0f);
}

bool DirectionalLight::IsActive()const
{
	return lightParam.isActive;
}

