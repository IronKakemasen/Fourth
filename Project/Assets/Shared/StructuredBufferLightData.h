#pragma once

#ifndef FOURTH_SHARED_STRUCTURED_BUFFER_LIGHT_DATA_H
#define FOURTH_SHARED_STRUCTURED_BUFFER_LIGHT_DATA_H

#ifdef __cplusplus

#include "../../Engine/Math/Vector/Vector3.h"
#include "../../Engine/LowerLayer/Resource/Light/LightStructure/AllLightsFwd.h"


class LightContext;

namespace Light
{
	enum class Type
	{
		kDirectionalLight,
		kPointLight,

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
			"PointLight"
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
		void ChangeDir(Vector3 const& dst_) { dir = dst_; }
		void ChangeColor(Vector3 const& dst_) { color = dst_; }
		void ChangeIntensity(float dst_) { intensity = dst_; }
		void ChangeIsActive(bool dst_) { isActive = dst_; }

	private:

		friend class LightContext;

		Vector3 dir = { 0.0f,-1.0f , 1.0f };
		Vector3 color = { 1.0f,1.0f,1.0f};
		float intensity = 1.0f;
		bool isActive = true;
	};

	struct PointLightCPU
	{
		void TranslateWorldPos(Vector3 const& dst_) { worldPos = dst_; }
		void ChangeColor(Vector3 const& dst_) { color = dst_; }
		void ChangeIntensity(float dst_) { intensity = dst_; }
		void ChangeIsActive(bool dst_) { isActive = dst_; }
		void ChangeRadius(float dst_) 
		{
			if (dst_ == 0.0f) return;
			radius = dst_;
		}

	private:

		friend class LightContext;

		Vector3 worldPos;
		float intensity = 1.0f;
		Vector3 color = { 1.0f,1.0f,1.0f };
		float radius = 10.0f;
		bool isActive = true;
	};

	struct PointLightGPU
	{
		Vector3 worldPos;
		float intensity = 1.0f;
		Vector3 color = { 1.0f,1.0f,1.0f };
		float invSqrRadius = 10.0f;
	};

	struct DirectionalLightGPU
	{
		Vector3 dir = { 0.0f,-1.0f , 1.0f };
		Vector3 color = { 1.0f,1.0f,1.0f };
		float intensity = 1.0f;
	};


	struct LightSrvIndices
	{
		SRVHeapIndex dirLightArrSrv = kInvalid;
		SRVHeapIndex pointLightArrSrv = kInvalid;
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

#endif

#endif