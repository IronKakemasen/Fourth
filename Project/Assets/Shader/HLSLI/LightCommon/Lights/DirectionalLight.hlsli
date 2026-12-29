#pragma once

#include "../../../../Shared/StructuredBufferLightData.h"
#include "../../../../Shared/ConstantBuffers.h"
#include "IncidentLight.hlsli"

StructuredBuffer<DirectionalLight> FetchDirLights()
{
    StructuredBuffer<LightSrvIndices> lightSrvIndices = ResourceDescriptorHeap[gLightArrBufSrvIndicesSrv];
    
    return ResourceDescriptorHeap[lightSrvIndices[0].dirLightArrSrv];
}


IncidentLight CalcDirLightIncidentLight(DirectionalLight light_)
{
    IncidentLight incidentLight;
    
    incidentLight.radiance = light_.color * light_.intensity;
    incidentLight.directionToLight = -light_.dir;
    
    return incidentLight;
}