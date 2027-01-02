#pragma once 




bool IsBehindDepth
(
    float4 screenPosition_,
    Texture2D<float> depthTex_
)
{
    uint2 pixelCoord = uint2(screenPosition_.xy);
    float srcDepth = depthTex_.Load(int3(pixelCoord, 0));
    
    return screenPosition_.z < srcDepth;
}
