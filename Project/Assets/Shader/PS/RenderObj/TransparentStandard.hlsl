#include "../../../Shared/StructuredBufferCameraData.h"


#include "../../HLSLI/ModelDrawCommon.hlsli"
#include "../../HLSLI/MaterialCommon.hlsli"
#include "../../HLSLI/SamplerCommon.hlsli"
#include "../../HLSLI/LightCommon/LightCommon.hlsli"
#include "../../HLSLI/ShadingCommon.hlsli"
#include "../../HLSLI/PassCommon.hlsli"



struct PixelShaderOutput
{
    float4 color : SV_Target0;
};

float4 CalcBaseColor(MaterialTransparent materialTransparent_,float2 texCoord_)
{
    if (IsInvalid(materialTransparent_.albedoIndex))
    {
        return materialTransparent_.baseColor;
    }

    Texture2D<float4> albedoTexture = ResourceDescriptorHeap[materialTransparent_.albedoIndex];
    float4 albedoTextureCol = SampleColor(albedoTexture, materialTransparent_.samplerState, texCoord_);

    return materialTransparent_.baseColor * albedoTextureCol;
}

float4 CalcReflectedColor(MS_StandardOutput input_, bool isFrontFace_)
{
    CameraData srcCameraData = WatchCamera(0);

    MaterialTransparent materialTransparent = LoadMaterialTransparent(gMaterialID);

    float4 baseColor = CalcBaseColor(materialTransparent, input_.texcoord);
    
    float roughnessSq = materialTransparent.roughness * materialTransparent.roughness;
    float3 normal = normalize(input_.normal);
    normal = isFrontFace_ ? normal : normal * -1.0f;
    float3 toCamera = normalize(srcCameraData.worldPos.xyz - input_.worldPosition);
    float NV = saturate(dot(normal, toCamera));
    float3 Ks = CalcSpecularCoe(baseColor.rgb, materialTransparent.metallic);

    return float4
    (
        CalcTotalReflectedLightColor
        (
            input_.worldPosition,
            baseColor.rgb, materialTransparent.metallic,
            toCamera, normal,
            NV, Ks, roughnessSq
        ), 
        baseColor.a
    );

}

PixelShaderOutput main(MS_StandardOutput input_, bool isFrontFace_ : SV_IsFrontFace)
{
    PixelShaderOutput output;

    //SceneOpaqueの深度バッファを参照
    Texture2D<float> sceneOpaqueDepth = WatchDepthBuffer(0);

    //SceneOpaqueの深度とシェーディング点の深度を比較して、奥側にあればさよなら
    if (IsBehindDepth(input_.position, sceneOpaqueDepth)) discard;

    float4 finalColor = float4(0, 0, 0, 0);
        
    finalColor += CalcReflectedColor(input_, isFrontFace_);
    
    output.color = finalColor;

    return output;
}