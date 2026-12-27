#pragma once

#include "../../Shared/StructuredBufferCameraData.h"
#include "../../Shared/ConstantBuffers.h"


CameraData AccessCamera(uint inedx_)
{
    StructuredBuffer<CameraData> cameraDataContainer = ResourceDescriptorHeap[gCameraContainerSrv];

    return cameraDataContainer[inedx_];
}
