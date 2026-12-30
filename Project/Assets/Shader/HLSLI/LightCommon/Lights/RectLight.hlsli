#pragma once

 #include "../../../../Shared/StructuredBufferLightData.h"
#include "../../../../Shared/ConstantBuffers.h"
#include "IncidentLight.hlsli"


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

float3 CalcRectLightDirectionToLight
(
    float3 worldPos_,
    float3 representativePoint_
)
{
    float3 toLight = representativePoint_ - worldPos_;
    return toLight * rsqrt(max(dot(toLight, toLight), 1e-6f));
}

bool IsRectLightFrontFace
(
    float3 directionToLight_,
    RectLight light_
)
{
    float3 toShadingPoint = -directionToLight_;
    float lightCos = dot(light_.lightNormal, toShadingPoint);

    return lightCos > 0.0f;
}

float3 CalcRectLightRadiance
(
    float distanceSq_,
    float3 directionToLight_,
    RectLight light_
)
{
    float3 toShadingPoint = -directionToLight_;
    float lightCos = dot(light_.lightNormal, toShadingPoint);

    float attenuation = saturate(1.0f - distanceSq_ * light_.invSqrRadius);

    attenuation *= attenuation;

    return light_.color * light_.intensity * lightCos * attenuation;
}

IncidentLight CalcRectLightIncidentLight
(
    float3 worldPos_,
    RectLight light_
)
{
    IncidentLight incidentLight;

    float3 representativePoint = CalcRectLightRepresentativePoint(worldPos_, light_);

    incidentLight.directionToLight = CalcRectLightDirectionToLight(worldPos_, representativePoint);

    if (!IsRectLightFrontFace(incidentLight.directionToLight, light_))
    {
        incidentLight.radiance = 0.0f;
        return incidentLight;
    }

    float3 toLight = representativePoint - worldPos_;
    float distanceSq = dot(toLight, toLight);

    incidentLight.radiance = CalcRectLightRadiance
    (
        distanceSq,
        incidentLight.directionToLight,
        light_
    );

    return incidentLight;
}