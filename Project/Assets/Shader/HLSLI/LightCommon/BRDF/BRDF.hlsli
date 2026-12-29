#pragma once

#include "Specular.hlsli"
#include "Diffuse.hlsli"


float3 ComputeTotalReflectedLight
(
    float3 diffuse_,
    float3 lightDir_, float3 toCamera_,
    float3 normal_, float NV_,
    float3 Ks_, float roughnessSq_
)
{
    float NL = saturate(dot(normal_, lightDir_));
    
    float3 specular = NL > 0.0f ? CookTorranceBRDF(lightDir_, toCamera_, normal_, NV_, NL, Ks_, roughnessSq_) : float3(0, 0, 0);
     
    return saturate((diffuse_ + specular) * NL);
}
