#include "../../../Shared/StructuredBufferCameraData.h"


#include "../../HLSLI/ModelDrawCommon.hlsli"
#include "../../HLSLI/MaterialCommon.hlsli"
#include "../../HLSLI/SamplerCommon.hlsli"
#include "../../HLSLI/LightCommon/LightCommon.hlsli"


struct PixelShaderOutput
{
    float4 color : SV_Target0;
};

static const float kMinRoughness = 0.045f;

PixelShaderOutput main(MS_StandardOutput input_)
{
    PixelShaderOutput output;

    StructuredBuffer<CameraData> cameraDataContainer = ResourceDescriptorHeap[gCameraContainerSrv];
    CameraData srcCameraData = cameraDataContainer[gPassConstants.cameraOffset];

    MaterialStandard materialStandard = LoadMaterialStandard(gMaterialID);

    Texture2D<float4> albedoTexture = ResourceDescriptorHeap[materialStandard.albedoIndex];
    float4 albedoTextureCol = SampleColor(albedoTexture, materialStandard.samplerState, input_.texcoord);

    float3 baseColor = materialStandard.baseColor.rgb * albedoTextureCol.rgb;
    float metallic = saturate(materialStandard.metallic);
    float roughness = clamp(materialStandard.roughness, kMinRoughness, 1.0f);
    float roughnessSq = roughness * roughness;

    float3 normal = normalize(input_.normal);
    float3 toCamera = normalize(srcCameraData.worldPos.xyz - input_.worldPosition);
    float NV = saturate(dot(normal, toCamera));
    float3 Ks = lerp(float3(0.04f, 0.04f, 0.04f), baseColor, metallic);

    float3 reflectedColor = CalcTotalReflectedLightColor
    (
        input_.worldPosition,
        baseColor, metallic,
        toCamera, normal,
        NV, Ks, roughnessSq
    );

    
    output.color = float4(reflectedColor, 1.0f);

    return output;
}