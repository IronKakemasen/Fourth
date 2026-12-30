#pragma once

#include "Lights/DirectionalLight.hlsli"
#include "Lights/PointLight.hlsli"
#include "Lights/RectLight.hlsli"
#include "Lights/SpotLight.hlsli"


#include "BRDF/BRDF.hlsli"


float3 CalcReflectedLightColor
(
    float3 diffuse_,
    IncidentLight incidentLight_,
    float3 toCamera_, float3 normal_,
    float NV_, float3 Ks_, float roughnessSq_
)
{
    float NL = saturate(dot(normal_, incidentLight_.directionToLight));
    float3 brdf = CalcBRDF(diffuse_, NL, incidentLight_.directionToLight, toCamera_, normal_, NV_, Ks_, roughnessSq_);

    return incidentLight_.radiance * brdf * NL;
}

    
float3 CalcTotalReflectedLightColor
(
    float3 worldPos_,
    float3 baseColor_, float metalic_,
    float3 toCamera_,float3 normal_, 
    float NV_, float3 Ks_, float roughnessSq_
)
{
    float3 totalReflectedCol = 0;    
    
    float3 diffuse = LambertDiffuseBRDF(baseColor_, metalic_);
    
    StructuredBuffer<PointLight> pointLights = FetchPointLights();
    uint activeCntPLights = gLightConstants.pointLightActiveCnt;
        
    for (uint i = 0; i < activeCntPLights; ++i)
    {
        IncidentLight incidentLight = CalcPointLightIncidentLight(worldPos_, pointLights[i]);

        totalReflectedCol += CalcReflectedLightColor
        (
            diffuse,
            incidentLight,
            toCamera_, normal_, 
            NV_, Ks_, roughnessSq_
        );
    }
    
    StructuredBuffer<DirectionalLight> directionalLights = FetchDirLights();
    uint activeCntDirLights = gLightConstants.dirLightActiveCnt;
    
    for (uint k = 0; k < activeCntDirLights; ++k)
    {
        IncidentLight incidentLight = CalcDirLightIncidentLight(directionalLights[k]);

        totalReflectedCol += CalcReflectedLightColor
        (
            diffuse,
            incidentLight,
            toCamera_, normal_,
            NV_, Ks_, roughnessSq_
        );
    }

    StructuredBuffer<RectLight> rectLights = FetchRectLights();
    uint activeCntRectLights = gLightConstants.rectLightActiveCnt;
    
    for (uint o = 0; o < activeCntRectLights; ++o)
    {
        IncidentLight incidentLight = CalcRectLightIncidentLight(worldPos_,rectLights[o]);

        totalReflectedCol += CalcReflectedLightColor
        (
            diffuse,
            incidentLight,
            toCamera_, normal_,
            NV_, Ks_, roughnessSq_
        );
    }

    StructuredBuffer<SpotLight> spotLights = FetchSpotLights();
    uint activeCntSpotLights = gLightConstants.spotLightActiveCnt;
    
    for (uint s = 0; s < activeCntSpotLights; ++s)
    {
        IncidentLight incidentLight = CalcSpotLightIncidentLight(worldPos_, spotLights[s]);

        totalReflectedCol += CalcReflectedLightColor
        (
            diffuse,
            incidentLight,
            toCamera_, normal_,
            NV_, Ks_, roughnessSq_
        );
    }

    return totalReflectedCol;
}





