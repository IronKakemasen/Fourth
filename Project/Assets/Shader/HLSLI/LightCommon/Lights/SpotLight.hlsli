#pragma once

#include "../../../../Shared/StructuredBufferLightData.h"
#include "../../../../Shared/ConstantBuffers.h"
#include "IncidentLight.hlsli"
#include "LightCalculation.hlsli"



StructuredBuffer<SpotLight> FetchSpotLights()
{
    StructuredBuffer<LightSrvIndices> lightSrvIndices = ResourceDescriptorHeap[gLightArrBufSrvIndicesSrv];
    
    return ResourceDescriptorHeap[lightSrvIndices[0].spotLightArrSrv];
}


float3 CalcSpotLightRadiance(float3 toLight_, float3 directionToLight_, SpotLight sLight_)
{
    static const float inv_4Pi = 1.0f / (4.0f * 3.14159265359f);

    float distAttenuation = CalcDistanceAttenuation(toLight_, sLight_.invSqrRadius);

    float cosAngle = dot(-directionToLight_, sLight_.dir);
    float angleAttenuation = saturate(cosAngle * sLight_.angleScale + sLight_.angleOffset);
    angleAttenuation *= angleAttenuation;

    return sLight_.color * sLight_.intensity * inv_4Pi * distAttenuation * angleAttenuation;
}

IncidentLight CalcSpotLightIncidentLight(float3 worldPos_, SpotLight sLight_)
{
    IncidentLight incidentLight;

    float3 toLight = sLight_.worldPos - worldPos_;
    incidentLight.directionToLight = toLight * rsqrt(max(dot(toLight, toLight), 1e-6f));
    incidentLight.radiance = CalcSpotLightRadiance(toLight, incidentLight.directionToLight, sLight_);

    return incidentLight;
}