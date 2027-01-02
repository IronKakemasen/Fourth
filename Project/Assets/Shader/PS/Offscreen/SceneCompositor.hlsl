#include "../../../Shared/ConstantBuffers.h"
#include "../../../Shared/StaticSampler.h"

#include "../../HLSLI/PassCommon.hlsli"


struct PSInput
{
    float4 position : SV_Position;
    float2 uv       : TEXCOORD0;
};

float4 main(PSInput input_) : SV_Target
{
    Texture2D<float4> sceneOpaqueTex = WatchColorBuffer(0);
    Texture2D<float4> sceneTransparentTex = WatchColorBuffer(1);

    float4 opaqueCol = sceneOpaqueTex.Sample(sampler_linearWrap, input_.uv);
    float4 transparentLayerCol = sceneTransparentTex.Sample(sampler_linearWrap, input_.uv);

    
    //transparentLayerCol.aは背景の不透明な色のうち、透明物に隠される割合
    //つまり、透明物に隠されない割合をopaqueColのrgbに透過のrgbを足している
    float3 rgb = opaqueCol.rgb * (1.0f - transparentLayerCol.a) + transparentLayerCol.rgb;

    return float4(rgb, opaqueCol.a);
}