#pragma once
#include "../../../../../Math/Vector/Vector3.h"

struct CameraDesc
{
	Vector3 pos{};
	Vector3 lookDir = { 0,0,1 };
	Vector3 rotation{};
	float rotationInterpolationCoe = 1.0f;

	float farClip = 1000.0f;
	float nearClip = 0.1f;
	float fovY = ProjectConfig::Window::kDefaultFovY;
	float aspectRatio = (float)ProjectConfig::Window::Width() / (float)ProjectConfig::Window::Height();
};

