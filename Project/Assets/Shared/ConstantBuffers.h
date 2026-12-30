#pragma once

#ifndef FOURTH_SHARED_CONSTANT_BUFFERS_H
#define FOURTH_SHARED_CONSTANT_BUFFERS_H

#ifdef __cplusplus

namespace ConstantBuffers
{
	enum class ConstantBufferBindSlots
	{
		kMeshDataContainerSrv,
		kTransformMatrixContainerSrv,
		kTextureContainer,
		kPassRefBufferIndicesSrv,
		kCameraContainerSrv,
		kMaterialArrBufferSrvIndicesSrv,
		kMaterialIDGroupArrBufferSrv,
		kLightArrBufSrvIndicesSrv

		, kCount
	};

	enum class RootConstantsBindSlots
	{
		kModelConstants = ConstantBufferBindSlots::kCount,
		kPassConstants,
		kFinalColorBufferSrv,
		kMaterialID,
		kLightConstants

		,kCount
	};


	constexpr uint8_t Num32BitValuesTable(RootConstantsBindSlots const slot_)
	{
		static UINT const numRootConstants = (UINT)RootConstantsBindSlots::kCount - (UINT)ConstantBufferBindSlots::kCount;
		UINT dstIndex = (UINT)slot_ - (UINT)ConstantBufferBindSlots::kCount;
		
		static constexpr uint8_t table[numRootConstants]
		{
			2,2,1,1,4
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

	struct LightConstantsCPUGPU
	{
		UINT dirLightActiveCnt{};
		UINT pointLightActiveCnt{};
		UINT spotLightActiveCnt{};
		UINT rectLightActiveCnt{};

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

struct LightConstants
{
	uint dirLightActiveCnt;
	uint pointLightActiveCnt;
	uint spotLightActiveCnt;
	uint rectLightActiveCnt;
};


cbuffer MeshDataIndexContainerSrvCB : register(b0)
{
	uint gMeshDataIndexContainerSrv;
}

cbuffer TransformMatrixContainerSrvCB : register(b1)
{
	uint gTransformMatrixContainerSrv;
}

cbuffer TextureContainerIndexCB : register(b2)
{
	uint gTextureContainerIndex;
}

cbuffer PassRefBufferContainerSrvCB : register(b3)
{
	uint gPassRefBufferContainerSrv;
}

cbuffer CameraContainerSrvCB : register(b4)
{
	uint gCameraContainerSrv;
}

cbuffer MaterialArrBufferSrvIndicesSrvCB : register(b5)
{
	uint gMaterialArrBufferSrvIndicesSrv;
}

cbuffer MaterialIDGroupArrBufferSrvCB : register(b6)
{
	uint gMaterialIDGroupArrBufferSrv;
}

cbuffer LightArrBufSrvIndicesSrvCB : register(b7)
{
	uint gLightArrBufSrvIndicesSrv;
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

ConstantBuffer<LightConstants> gLightConstants : register(b12);


#endif

#endif 