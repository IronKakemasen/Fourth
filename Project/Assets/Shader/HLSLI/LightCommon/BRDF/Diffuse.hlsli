#pragma once

float3 LambertDiffuseBRDF(float3 baseColor_, float metalic_)
{
    return baseColor_ * (1.0f - metalic_) * 0.31830988618;
}

