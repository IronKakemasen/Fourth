#pragma once

#include "../../../../Shared/StructuredBufferLightData.h"
#include "../../../../Shared/ConstantBuffers.h"
#include "IncidentLight.hlsli"
#include "LightCalculation.hlsli"


StructuredBuffer<RectLight> FetchRectLights()
{
    StructuredBuffer<LightSrvIndices> lightSrvIndices = ResourceDescriptorHeap[gLightArrBufSrvIndicesSrv];
    
    return ResourceDescriptorHeap[lightSrvIndices[0].rectLightArrSrv];
}

float3 CalcRectLightRepresentativePoint
(
    float3 worldPos_,
    RectLight light_
)
{
    float3 toCenter = worldPos_ - light_.worldPos;

    float x = dot(toCenter, light_.axisX);
    float y = dot(toCenter, light_.axisY);

    x = clamp(x, -light_.halfWidth, light_.halfWidth);
    y = clamp(y, -light_.halfHeight, light_.halfHeight);

    return light_.worldPos + light_.axisX * x + light_.axisY * y;
}

float3 CalcRectLightRadiance
(
    float distanceSq_,
    float lightCos_,
    RectLight light_
)
{
    static const float inv_4Pi = 1.0f / (4.0f * 3.14159265359f);
    static const float minDistance = 0.01f;

    float area = 4.0f * light_.halfWidth * light_.halfHeight;

    float attenuation = 1.0f / max(distanceSq_ + area, minDistance * minDistance);
    attenuation *= SmoothDistanceAttenuation(distanceSq_, light_.invSqrRadius);

    return light_.color * light_.intensity * inv_4Pi * lightCos_ * attenuation;
}

IncidentLight CalcRectLightIncidentLight
(
    float3 worldPos_,
    RectLight light_
)
{
    IncidentLight incidentLight;

    float3 representativePoint = CalcRectLightRepresentativePoint(worldPos_, light_);

    float3 toLight = representativePoint - worldPos_;
    float distanceSq = dot(toLight, toLight);

    incidentLight.directionToLight = toLight * rsqrt(max(distanceSq, 1e-6f));

    float lightCos = dot(light_.lightNormal, -incidentLight.directionToLight);

    if (lightCos <= 0.0f)
    {
        incidentLight.radiance = 0.0f;
        return incidentLight;
    }

    incidentLight.radiance = CalcRectLightRadiance(distanceSq, lightCos, light_);

    return incidentLight;
}
