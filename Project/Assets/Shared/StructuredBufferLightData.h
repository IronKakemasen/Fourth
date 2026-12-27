#pragma once

#ifndef FOURTH_SHARED_STRUCTURED_BUFFER_LIGHT_DATA_H
#define FOURTH_SHARED_STRUCTURED_BUFFER_LIGHT_DATA_H

#ifdef __cplusplus

#include "../../Engine/Math/Transform/Transform.h"

class LightContext;

namespace StructuredBufferLightData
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
		static_assert(type != Type::kCount, "dont select kCount(StructuredBufferLightData::CheckIsValid())");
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
			"StructuredBufferLightData.h"
		);

		return table[UINT(type_)];
	}

	template<StructuredBufferLightData::Type type>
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
		auto& RefTransform() {return trans;}
		void ChangeColor(Vector3 const& dst_) { color = dst_; }
		void ChangeIntensity(float dst_) { intensity = dst_; }
		void ChangeIsActive(bool dst_) { isActive = dst_; }
		void ChangeRadius(float dst_) 
		{
			if (dst_ == 0.0f) return;
			invSqrRadius = 1.0f / (dst_ * dst_);
		}

	private:

		friend class LightContext;

		Transform trans;
		float intensity = 1.0f;
		Vector3 color = { 1.0f,1.0f,1.0f };
		float invSqrRadius{};
		bool isActive = true;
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


	struct LightSrvIndices
	{
		SRVHeapIndex dirLightArrSrv = kInvalid;
		SRVHeapIndex pointLightArrSrv = kInvalid;
	};
	static_assert
	(
		sizeof(LightSrvIndices) == sizeof(SRVHeapIndex) * (UINT)Type::kCount,
		"Detected LightSrvIndices Size UnMatching (StructuredBufferLightData.h)"
	);


	template<>
	struct LightTypeTraits<StructuredBufferLightData::Type::kDirectionalLight>
	{
		using LightClass = typename StructuredBufferLightData::DirectionalLightGPU;
		using LightClassCPU = typename StructuredBufferLightData::DirectionalLightCPU;
		static constexpr UINT kNumCreate = (UINT)ProjectConfig::Render::BufferSize::kDirectionalLight;
		static inline std::string const kName = "DirLight";
	};

	template<>
	struct LightTypeTraits<StructuredBufferLightData::Type::kPointLight>
	{
		using LightClass = typename StructuredBufferLightData::PointLightGPU;
		using LightClassCPU = typename StructuredBufferLightData::PointLightCPU;
		static constexpr UINT kNumCreate = (UINT)ProjectConfig::Render::BufferSize::kPointLight;
		static inline std::string const kName = "PointLight";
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