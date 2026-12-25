#pragma once

#ifndef FOURTH_SHARED_STRUCTURED_BUFFER_LIGHT_DATA_H
#define FOURTH_SHARED_STRUCTURED_BUFFER_LIGHT_DATA_H

#ifdef __cplusplus

#include "../../Engine/Math/Vector/Vector3.h"

namespace StructuredBufferLightData
{
	
	struct DirectionalLightCPU
	{
		Vector3 dir = { 0.0f,-1.0f , 1.0f };
		Vector3 color = { 1.0f,1.0f,1.0f};
		float intensity = 1.0f;
		bool isActive = true;
	};

	struct PointLightCPU
	{
		Vector3 pos;
		float intensity = 1.0f;
		Vector3 color = { 1.0f,1.0f,1.0f };
		float invSqrRadius;
		bool isActive{};
	};

	struct PointLightGPU
	{
		Vector3 pos;
		float intensity = 1.0f;
		Vector3 color = { 1.0f,1.0f,1.0f };
		float invSqrRadius;
	};

	struct DirectionalLightGPU
	{
		Vector3 dir = { 0.0f,-1.0f , 1.0f };
		Vector3 color = { 1.0f,1.0f,1.0f };
		float intensity = 1.0f;
	};

}

#else

struct DirectionalLight
{
	float3 dir;
	float3 color;
	float intensity;
};

struct PointLight
{
	float3 pos;
	float intensity;
	float3 color;
	float invSqrRadius;
};

#endif

#endif