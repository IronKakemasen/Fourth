#pragma once

#include "../../../../Shared/StructuredBufferLightData.h"
#include "../../../../Shared/ConstantBuffers.h"
#include "IncidentLight.hlsli"


StructuredBuffer<PointLight> FetchPointLights()
{
    StructuredBuffer<LightSrvIndices> lightSrvIndices = ResourceDescriptorHeap[gLightArrBufSrvIndicesSrv];
    
    return ResourceDescriptorHeap[lightSrvIndices[0].pointLightArrSrv];
}

float SmoothDistanceAttenuation(float sqrDistance_, float invSqrRadius_)
{
    float factor = sqrDistance_ * invSqrRadius_;
    float smoothFactor = saturate(1.0f - (factor * factor));
    return smoothFactor * smoothFactor;
}

float CalcDistanceAttenuation(float3 unnormalizedToObject_, float invSqrRadius_)
{
    const float minDistance = 0.01f;
    
    float sqrDist = dot(unnormalizedToObject_, unnormalizedToObject_);
    float attenuation = 1.0f / max(sqrDist, minDistance * minDistance);

    attenuation *= SmoothDistanceAttenuation(sqrDist, invSqrRadius_);

    return attenuation;
}

float3 CalcPointLightRadiance(float3 worldPos_, PointLight pLight_)
{
    static const float inv_4Pi = 1.0f / (4.0f * 3.14159265359f);

    float3 dif = pLight_.worldPos - worldPos_;
    float att = CalcDistanceAttenuation(dif, pLight_.invSqrRadius);
    
    return pLight_.color * att * inv_4Pi * pLight_.intensity;
}

IncidentLight CalcPointLightIncidentLight(float3 worldPos_, PointLight pLight_)
{
    IncidentLight incidentLight;
    
    incidentLight.radiance = CalcPointLightRadiance(worldPos_, pLight_);
    incidentLight.directionToLight = normalize(pLight_.worldPos - worldPos_);
    
    return incidentLight;
}

