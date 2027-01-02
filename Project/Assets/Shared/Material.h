#pragma once
#ifndef FOURTH_SHARED_MATERIAL_H
#define FOURTH_SHARED_MATERIAL_H

#include "StaticSampler.h"

#ifdef __cplusplus

#include "../../Engine/LowerLayer/Buffer/BufferDefinition/TextureComponent.h"
#include "../../Engine/Math/Vector/Vector4.h"

class ModelContext;
class Materials;

namespace Material
{
    enum class Type
    {
        kStandard,
        kGridLine,
        kTransparent,
        
        
        
       
        kOffscreen,
        kNone,
        kCount

    };

    static constexpr UINT kNumParamExists = 3;

    inline std::string const& MaterialString(Type type_)
    {
        static std::string typeStringTable[kNumParamExists] =
        {
            "Standard",
            "GridLine",
            "Transparent"
        };

#ifdef _DEBUG

        ErrorMessageOutput::Assert::DetectError
        (
            (UINT)type_ < kNumParamExists,
            "detected unselectable Type",
            "Material.h"
        );

#endif // _DEBUG

        return typeStringTable[UINT(type_)];
    }


    template<Material::Type>
    struct MaterialTypeTraits;

    template<Material::Type type>
    inline void CheckIsMaterialTypeAttachable()
    {
        static_assert
        (
            ((UINT)type < (UINT)Type::kOffscreen),
            "Detected unattachable Material Type (Material.h)"
        );
    }

    struct MaterialIndexGroupCPUGPU
    {
        UINT standardIndex = kInvalid;
        UINT gridLineIndex = kInvalid;
        UINT transparentIndex = kInvalid;

    };
    static_assert
    (
        sizeof(MaterialIndexGroupCPUGPU) == sizeof(UINT) * kNumParamExists,
        "MaterialIndexGroupCPUGPU is incomplete"
    );

    struct MaterialArrBufferSrvIndexGroupCPUGPU
    {
        SRVHeapIndex standardSrv = kInvalid;
        SRVHeapIndex gridLineSrv = kInvalid;
        SRVHeapIndex transparentLineSrv = kInvalid;
    };
    static_assert
    (
        sizeof(MaterialArrBufferSrvIndexGroupCPUGPU) == sizeof(SRVHeapIndex) * kNumParamExists,
        "MaterialArrBufferSrvIndexGroupCPUGPU is incomplete"
    );

    struct StandardCPU
    {
        std::string albedoTexture = "";
        std::string normalTexture = "";
        std::string emissiveTexture = "";
        Vector4<float> baseColor = { float(kInvalid),float(kInvalid),float(kInvalid),float(kInvalid) };
        float roughness = 0.72f;
        float metallic = 0.9f;
        StaticSampler::SamplerState albedoTexSamplerState = StaticSampler::SamplerState::kLinearClamp;
    };

    struct StandardGPU
    {
        friend class ModelContext;
        friend class Materials;

    private:

        SRVHeapIndex albedoTexture = kInvalid;
        SRVHeapIndex normalTexture = kInvalid;
        SRVHeapIndex emissiveTexture = kInvalid;
        Vector4<float> baseColor = { float(kInvalid),float(kInvalid),float(kInvalid),float(kInvalid) };
        float roughness = 0.72f;
        float metallic = 0.9f;
        StaticSampler::SamplerState albedoTexSamplerState = StaticSampler::SamplerState::kLinearClamp;

    public:

        void ChangeRoughness(float dst_) { roughness = dst_; }
        void ChangeMetallic(float dst_) { metallic = dst_; }
        void ChangeColor(Vector4<float> const& dst_) { baseColor = dst_; }
        void ChangeAlbedoTexSamplerState(StaticSampler::SamplerState dst_) { albedoTexSamplerState = dst_; }
        template<TextureComponent::TextureType textureType>
        void ChangeTexture(SRVHeapIndex dst_)
        {
            static_assert
            (
                (UINT)textureType < (UINT)TextureComponent::TextureType::kSprite,
                "Detected Invalid TextureType Material.h"
            );

            if constexpr (textureType == TextureComponent::TextureType::kAlbedo) albedoTexture = dst_;
            else if constexpr (textureType == TextureComponent::TextureType::kEmissive) emissiveTexture = dst_;
            else if constexpr (textureType == TextureComponent::TextureType::kNormal) normalTexture = dst_;
        }

    };

    struct TransparentCPUGPU
    {
        friend class ModelContext;
        friend class Materials;

    private:

        SRVHeapIndex albedoTexture = kInvalid;
        Vector4<float> baseColor = { 1.0f,1.0f,1.0f,0.25f};
        float roughness = 0.72f;
        float metallic = 0.9f;
        StaticSampler::SamplerState albedoTexSamplerState = StaticSampler::SamplerState::kLinearClamp;

    public:

        void ChangeRoughness(float dst_) { roughness = dst_; }
        void ChangeMetallic(float dst_) { metallic = dst_; }
        void ChangeColor(Vector4<float> const& dst_) { baseColor = dst_; }
        void ChangeAlbedoTexSamplerState(StaticSampler::SamplerState dst_) { albedoTexSamplerState = dst_; }
        template<TextureComponent::TextureType textureType>
        void ChangeAlbedoTexture(SRVHeapIndex dst_){albedoTexture = dst_;}
    };

    struct GridLineCPUGPU
    {
        friend class Materials;

    private:

        Vector4<float> gridColor = { 0.1f, 0.175f, 0.3f, 1.0f };
        Vector4<float> backgroundColor = { 0.05f, 0.05f, 0.05f, 1.0f };

    public:

        void ChangeGridColor(Vector4<float> const& dst_) { gridColor = dst_; }
        void ChangeBackgroundColor(Vector4<float> const& dst_) { backgroundColor = dst_; }

    };

    using MaterialUniqueTuple = std::tuple
    <
        std::unique_ptr<StandardGPU>,
        std::unique_ptr<GridLineCPUGPU>,
        std::unique_ptr<TransparentCPUGPU>
    >;

}

template<>
struct Material::MaterialTypeTraits<Material::Type::kStandard>
{
    static constexpr UINT kReserveSize = 200;
    static inline const std::string kName = "Standard";
    using dataType = Material::StandardGPU;
};

template<>
struct Material::MaterialTypeTraits<Material::Type::kGridLine>
{
    static constexpr UINT kReserveSize = 3;
    static inline const std::string kName = "GridLine";
    using dataType = Material::GridLineCPUGPU;
};

template<>
struct Material::MaterialTypeTraits<Material::Type::kTransparent>
{
    static constexpr UINT kReserveSize = 200;
    static inline const std::string kName = "Transparent";
    using dataType = Material::TransparentCPUGPU;
};



#else

struct MaterialStandard
{
    uint albedoIndex;
    uint normalIndex;
    uint emissiveIndex;
    float4 baseColor;
    float roughness;
    float metallic;
    uint samplerState;
};

struct MaterialGridLine
{
    float4 gridColor;
    float4 backgroundColor;
};

struct MaterialTransparent
{
    uint albedoIndex;
    float4 baseColor;
    float roughness;
    float metallic;
    uint samplerState;
};

struct MaterialIndexGroup
{
    uint standardIndex;
    uint gridLineIndex;
    uint transparentIndex;
};

struct MaterialArrBufferSrvIndexGroup
{
    uint standardSrv;
    uint gridLineSrv;
    uint transparentSrv;

};


#endif

#endif
