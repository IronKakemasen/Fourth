#pragma once

#ifndef FOURTH_SHARED_STRUCTURED_BUFFER_LIGHT_DATA_H
#define FOURTH_SHARED_STRUCTURED_BUFFER_LIGHT_DATA_H

#ifdef __cplusplus

#include "../../Engine/Math/Vector/Vector3.h"
#include "../../Engine/LowerLayer/Resource/Light/LightStructure/AllLightsFwd.h"


namespace Light
{
	enum class Type
	{
		kDirectionalLight,
		kPointLight,
		kSpotLight,
		kRectLight,

		kCount
	};

	template<Type type>
	inline void CheckIsValid()
	{
		static_assert(type != Type::kCount, "dont select kCount(Light::CheckIsValid())");
	}

	inline std::string const& NameTable(Type type_)
	{
		static std::string table[(UINT)Type::kCount]
		{
			"DirectionalLight",
			"PointLight",
			"SpotLight",
			"RectLight"
		};

		ErrorMessageOutput::Assert::DetectError
		(
			type_ != Type::kCount,
			"do not select KType",
			"Light.h"
		);

		return table[UINT(type_)];
	}

	template<Light::Type type>
	struct LightTypeTraits;

	struct DirectionalLightCPU
	{
		Vector3 dir = { 0.0f,1.0f , 0.0f};
		Vector3 color = { 1.0f,1.0f,1.0f};
		float intensity = 1.0f;
		bool isActive = true;
	};

	struct PointLightCPU
	{
		Vector3 worldPos;
		float intensity = 1.0f;
		Vector3 color = { 1.0f,1.0f,1.0f };
		float radius = 200.0f;
		bool isActive = true;
	};

	struct SpotLightCPU
	{
		Vector3 worldPos = {0,3.0f,0};
		Vector3 dir = { 0.0f,-1.0f,0.0f };
		Vector3 color = { 1.0f,1.0f,1.0f };
		float intensity = 300.0f;
		float radius = 30.0f;
		float innerAngleDeg = 20.0f;
		float outerAngleDeg = 30.0f;
		bool isActive = true;
	};

	struct RectLightCPU
	{
		Vector3 worldPos;
		Vector3 rotationDeg = {90.0f,0.0f,0.0f};
		Vector3 color = { 1.0f,1.0f,1.0f };
		float intensity = 300.0f;
		float radius = 10.0f;
		float width = 4.0f;
		float height = 2.0f;
		bool isActive = true;
	};

	struct PointLightGPU
	{
		Vector3 worldPos;
		float intensity{};
		Vector3 color{};
		float invSqrRadius = 1.0f;
	};

	struct DirectionalLightGPU
	{
		Vector3 dir = { 0.0f,1.0f , 1.0f };
		Vector3 color{};
		float intensity{};
	};

	struct SpotLightGPU
	{
		Vector3 worldPos;
		float intensity{};
		Vector3 color{};
		float invSqrRadius = 1.0f;
		Vector3 dir = { 0.0f,-1.0f,0.0f };
		float angleScale{};
		float angleOffset{};
	};

	struct RectLightGPU
	{
		Vector3 worldPos;
		float intensity{};
		Vector3 color;
		float invSqrRadius = 1.0f;
		Vector3 axisX = { 1.0f,0.0f,0.0f };
		Vector3 axisY = { 0.0f,1.0f,0.0f };
		float halfWidth{};
		float halfHeight{};
		Vector3 lightNormal;
	};

	struct LightSrvIndices
	{
		SRVHeapIndex dirLightArrSrv = kInvalid;
		SRVHeapIndex pointLightArrSrv = kInvalid;
		SRVHeapIndex spotLightArrSrv = kInvalid;
		SRVHeapIndex rectLightArrSrv = kInvalid;

	};
	static_assert
	(
		sizeof(LightSrvIndices) == sizeof(SRVHeapIndex) * (UINT)Type::kCount,
		"Detected LightSrvIndices Size UnMatching (Light.h)"
	);


	template<>
	struct LightTypeTraits<Light::Type::kDirectionalLight>
	{
		using LightClass = typename DirectionalLight;
		using LightClassGPU = typename DirectionalLightGPU;
		using LightClassCPU = typename DirectionalLightCPU;
		static constexpr UINT kNumCreate = (UINT)ProjectConfig::Render::BufferSize::kDirectionalLight;
		static inline std::string const kName = "DirLight";
	};

	template<>
	struct LightTypeTraits<Light::Type::kPointLight>
	{
		using LightClass = typename PointLight;
		using LightClassGPU = typename PointLightGPU;
		using LightClassCPU = typename PointLightCPU;
		static constexpr UINT kNumCreate = (UINT)ProjectConfig::Render::BufferSize::kPointLight;
		static inline std::string const kName = "PointLight";
	};

	template<>
	struct LightTypeTraits<Light::Type::kSpotLight>
	{
		using LightClass = typename SpotLight;
		using LightClassGPU = typename SpotLightGPU;
		using LightClassCPU = typename SpotLightCPU;
		static constexpr UINT kNumCreate = (UINT)ProjectConfig::Render::BufferSize::kSpotLight;
		static inline std::string const kName = "SpotLight";
	};

	template<>
	struct LightTypeTraits<Light::Type::kRectLight>
	{
		using LightClass = typename RectLight;
		using LightClassGPU = typename RectLightGPU;
		using LightClassCPU = typename RectLightCPU;
		static constexpr UINT kNumCreate = (UINT)ProjectConfig::Render::BufferSize::kRectLight;
		static inline std::string const kName = "RectLight";
	};

	template<Light::Type type>
	using LightClass = Light::LightTypeTraits<type>::LightClass;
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
	float3 worldPos;
	float intensity;
	float3 color;
	float invSqrRadius;
};

struct SpotLight
{
	float3 worldPos;
	float intensity;
	float3 color;
	float invSqrRadius;
	float3 dir;
	float angleScale;
	float angleOffset;
};

struct RectLight
{
	float3 worldPos;
	float intensity;
	float3 color;
	float invSqrRadius;
	float3 axisX;
	float3 axisY;
	float halfWidth;
	float halfHeight;
	float3 lightNormal;
};

struct LightSrvIndices
{
	uint dirLightArrSrv;
	uint pointLightArrSrv;
	uint spotLightArrSrv;
	uint rectLightArrSrv;

};


#endif

#endif