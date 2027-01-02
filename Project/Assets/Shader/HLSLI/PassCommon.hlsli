#pragma once
#include "../../Shared/StructuredBufferCameraData.h"
#include "../../Shared/ConstantBuffers.h"


bool IsInvalid(uint index_)
{
    return index_ == 0xFFFFFFFFu;
}


CameraData WatchCamera(uint index_)
{
    StructuredBuffer<CameraData> cameraDataContainer = ResourceDescriptorHeap[gCameraContainerSrv];
    
    return cameraDataContainer[gPassConstants.cameraOffset + index_];
}

Texture2D<float4> WatchColorBuffer(uint index_)
{
    StructuredBuffer<uint> refBufferSrvIndices = ResourceDescriptorHeap[gPassRefBufferContainerSrv];
    
    return ResourceDescriptorHeap[refBufferSrvIndices[gPassConstants.refBufferOffset + index_]];
}

Texture2D<float> WatchDepthBuffer(uint index_)
{
    StructuredBuffer<uint> refBufferSrvIndices = ResourceDescriptorHeap[gPassRefBufferContainerSrv];

    return ResourceDescriptorHeap[refBufferSrvIndices[gPassConstants.refBufferOffset + index_]];
}

