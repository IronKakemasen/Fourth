#pragma once 


float SmoothDistanceAttenuation(float sqrDistance_, float invSqrRadius_)
{
    float factor = sqrDistance_ * invSqrRadius_;
    float smoothFactor = saturate(1.0f - (factor * factor));
    return smoothFactor * smoothFactor;
}

