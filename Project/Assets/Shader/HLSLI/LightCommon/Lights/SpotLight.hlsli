#pragma once

#include "../../../../Shared/StructuredBufferLightData.h"
#include "../../../../Shared/ConstantBuffers.h"
#include "IncidentLight.hlsli"



StructuredBuffer<SpotLight> FetchSpotLights()
{
    StructuredBuffer<LightSrvIndices> lightSrvIndices = ResourceDescriptorHeap[gLightArrBufSrvIndicesSrv];
    
    return ResourceDescriptorHeap[lightSrvIndices[0].spotLightArrSrv];
}


float3 CalcSpotLightRadiance(float3 worldPos_, SpotLight sLight_)
{
    float3 toLight = sLight_.worldPos - worldPos_;
    float distanceSq = dot(toLight, toLight);

    float distAttenuation = saturate(1.0f - distanceSq * sLight_.invSqrRadius);
    distAttenuation *= distAttenuation;

    float3 directionToLight = normalize(toLight);
    float cosAngle = dot(-directionToLight, sLight_.dir);

    float angleAttenuation = saturate(cosAngle * sLight_.angleScale + sLight_.angleOffset);

    angleAttenuation *= angleAttenuation;

    return sLight_.color * sLight_.intensity * distAttenuation * angleAttenuation;
}

IncidentLight CalcSpotLightIncidentLight(float3 worldPos_, SpotLight sLight_)
{
    IncidentLight incidentLight;

    incidentLight.radiance = CalcSpotLightRadiance(worldPos_, sLight_);
    incidentLight.directionToLight = normalize(sLight_.worldPos - worldPos_);

    return incidentLight;
}