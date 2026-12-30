#include "../../../Shared/StructuredBufferCameraData.h"


#include "../../HLSLI/ModelDrawCommon.hlsli"
#include "../../HLSLI/MaterialCommon.hlsli"
#include "../../HLSLI/SamplerCommon.hlsli"
#include "../../HLSLI/LightCommon/LightCommon.hlsli"


struct PixelShaderOutput
{
    float4 color : SV_Target0;
};


float3 CalcReflectedColor(MS_StandardOutput input_)
{
    StructuredBuffer<CameraData> cameraDataContainer = ResourceDescriptorHeap[gCameraContainerSrv];
    CameraData srcCameraData = cameraDataContainer[gPassConstants.cameraOffset];

    MaterialStandard materialStandard = LoadMaterialStandard(gMaterialID);

    Texture2D<float4> albedoTexture = ResourceDescriptorHeap[materialStandard.albedoIndex];
    float4 albedoTextureCol = SampleColor(albedoTexture, materialStandard.samplerState, input_.texcoord);

    float3 baseColor = materialStandard.baseColor.rgb * albedoTextureCol.rgb;
    float roughnessSq = materialStandard.roughness * materialStandard.roughness;
    float3 normal = normalize(input_.normal);
    float3 toCamera = normalize(srcCameraData.worldPos.xyz - input_.worldPosition);
    float NV = saturate(dot(normal, toCamera));
    float3 Ks = CalcSpecularCoe(baseColor, materialStandard.metallic);

    return CalcTotalReflectedLightColor
    (
        input_.worldPosition,
        baseColor, materialStandard.metallic,
        toCamera, normal,
        NV, Ks, roughnessSq
    );

}

PixelShaderOutput main(MS_StandardOutput input_, bool isFrontFace_ : SV_IsFrontFace)
{
    PixelShaderOutput output;

    float4 finalColor = float4(0, 0, 0, 1);
        
    if (isFrontFace_) finalColor.rgb += CalcReflectedColor(input_);
    
    output.color = finalColor;

    return output;
}