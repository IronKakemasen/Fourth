#pragma once

#ifndef FOURTH_SHARED_CONSTANT_BUFFERS_H
#define FOURTH_SHARED_CONSTANT_BUFFERS_H

#ifdef __cplusplus
#include "../../Engine/Math/Vector/Vector4.h"

namespace ConstantBuffers
{
	enum class ConstantBufferBindSlots
	{
		kMeshDataContainer,
		kTransformMatrixContainer,
		kTextureContainer,
		kPassRefBufferIndices,
		kCameraContainer,
		kMaterialArrBufferSrvIndicesSrvIndex,
		kMaterialIDGroupArrBufferSrv,
		kLightArrBufSrvIndicesSrvIndex

		, kCount
	};

	enum class RootConstantsBindSlots
	{
		kModelConstants = ConstantBufferBindSlots::kCount,
		kPassConstants,
		kFinalColorBufferSrv,
		kMaterialID

		,kCount
	};


	constexpr uint8_t Num32BitValuesTable(RootConstantsBindSlots const slot_)
	{
		static UINT const numRootConstants = (UINT)RootConstantsBindSlots::kCount - (UINT)ConstantBufferBindSlots::kCount;
		UINT dstIndex = (UINT)slot_ - (UINT)ConstantBufferBindSlots::kCount;
		
		static constexpr uint8_t table[numRootConstants]
		{
			2,2,1,1
		};

		return table[dstIndex];
	}


	struct ModelConstantsCPUGPU
	{
		MeshDataID meshDataID;
		UINT transformMatrixID;
	};

	struct PassConstantsCPUGPU
	{
		uint32_t refBufferOffset{};
		uint32_t cameraOffset{};
	};
}


#else


struct ModelConstants
{
	uint meshDataID;
	uint transformMatrixID;
};

struct PassConstants
{
	uint refBufferOffset;
	uint cameraOffset;
};


cbuffer MeshDataIndexContainerCB : register(b0)
{
	uint gMeshDataIndexContainer;
}

cbuffer TransformMatrixContainerIndexCB : register(b1)
{
	uint gTransformMatrixContainerIndex;
}

cbuffer TextureContainerIndexCB : register(b2)
{
	uint gTextureContainerIndex;
}

cbuffer PassRefBufferContainerIndexCB : register(b3)
{
	uint gPassRefBufferContainerIndex;
}

cbuffer CameraContainerIndexCB : register(b4)
{
	uint gCameraContainerSrvIndex;
}

cbuffer MaterialArrBufferSrvIndicesSrvIndexCB : register(b5)
{
	uint gMaterialArrBufferSrvIndicesSrvIndex;
}

cbuffer MaterialIDGroupArrBufferSrvCB : register(b6)
{
	uint gMaterialIDGroupArrBufferSrv;
}

cbuffer LightArrBufSrvIndicesSrvIndexCB : register(b7)
{
	uint srv;
}









ConstantBuffer<ModelConstants> gModelConstants: register(b8);

ConstantBuffer<PassConstants> gPassConstants: register(b9);

cbuffer FinalColorBufferSrvCB : register(b10)
{
	uint gFinalColorBufferSrv;
}

cbuffer MaterialIDCB : register(b11)
{
	uint gMaterialID;
}



#endif

#endif 