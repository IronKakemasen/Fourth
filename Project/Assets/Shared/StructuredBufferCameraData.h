#pragma once
#ifndef FOURTH_SHARED_STRUCTURED_BUFFER_CAMERA_DATA_H
#define FOURTH_SHARED_STRUCTURED_BUFFER_CAMERA_DATA_H

#ifdef __cplusplus

#include "../../Engine/Math/Vector/Vector4.h"
#include "../../Engine/Math/Matrix/Matrix4x4.h"

namespace StructuredBufferCameraData
{
	enum class SocketTag
	{		 
		kMain,		 




		kCount,

		kNone		 
	};

	template<SocketTag tag>
	inline void CheckAvailable()
	{
		static_assert(tag < SocketTag::kCount);
	}

	inline std::string const& SocketName(SocketTag tag_)
	{
#ifdef _DEBUG

		ErrorMessageOutput::Assert::DetectError
		(
			tag_ != SocketTag::kCount,
			"do not select kCount at SocketName()",
			"StructuredBufferCameraData.h"
		);

#endif // _DEBUG

		static std::string nameTable[(UINT)SocketTag::kCount]
		{
			"Main"
		};

		return nameTable[UINT(tag_)];
	}


	struct CameraDataCPUGPU
	{		
		Matrix4x4 view;
		Matrix4x4 proj;
		Matrix4x4 viewProj;
		Vector4<float> worldPos;
		Vector4<float> lookDir;
	};

}

#else


struct CameraData
{
	row_major float4x4 view;
	row_major float4x4 proj;
	row_major float4x4 viewProj;
	float4 worldPos;
	float4 lookDir;
};


#endif

#endif