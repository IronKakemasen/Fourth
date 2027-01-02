#pragma once

#include "../../Shared/Material.h"
#include "../../Shared/ConstantBuffers.h"


MaterialIndexGroup WatchIndexGroup(uint materialID_)
{
    StructuredBuffer<MaterialIndexGroup> indexGroupArr =
        ResourceDescriptorHeap[gMaterialIDGroupArrBufferSrv];

    return indexGroupArr[materialID_];
}

MaterialStandard LoadMaterialStandard(uint materialID_)
{
    StructuredBuffer<MaterialArrBufferSrvIndexGroup> srvGroupBuffer =
        ResourceDescriptorHeap[gMaterialArrBufferSrvIndicesSrv];

    MaterialIndexGroup indexGroup = WatchIndexGroup(materialID_);

    StructuredBuffer<MaterialStandard> materialArr =
        ResourceDescriptorHeap[srvGroupBuffer[0].standardSrv];

    return materialArr[indexGroup.standardIndex];
}

MaterialGridLine LoadMaterialGridLine(uint materialID_)
{
    StructuredBuffer<MaterialArrBufferSrvIndexGroup> srvGroupBuffer =
        ResourceDescriptorHeap[gMaterialArrBufferSrvIndicesSrv];

    MaterialIndexGroup indexGroup = WatchIndexGroup(materialID_);

    StructuredBuffer<MaterialGridLine> materialArr =
        ResourceDescriptorHeap[srvGroupBuffer[0].gridLineSrv];

    return materialArr[indexGroup.gridLineIndex];
}

MaterialTransparent LoadMaterialTransparent(uint materialID_)
{
    StructuredBuffer<MaterialArrBufferSrvIndexGroup> srvGroupBuffer =
        ResourceDescriptorHeap[gMaterialArrBufferSrvIndicesSrv];

    MaterialIndexGroup indexGroup = WatchIndexGroup(materialID_);

    StructuredBuffer<MaterialTransparent> materialArr =
        ResourceDescriptorHeap[srvGroupBuffer[0].transparentSrv];


    return materialArr[indexGroup.transparentIndex];
}

