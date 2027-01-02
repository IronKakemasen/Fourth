#pragma once

namespace RenderStateComponent
{
    //追加したら下の変換関数もね
    enum class BlendMode
    {
        kOpaque,
        kAlphaBlend,
        kAdditive,
        ///RenderPass専用！！！
        kDependsRenderPass
        ,kCount

        ///RenderPass専用！！！
        ,kDependsModel
        ,kRevealage
        ,kAccumulation
    };

    enum class FillMode
    {
        kWireFrame,
        kSolid
        ,kCount
    };

    enum class CullMode
    {
        kNone,
        kFront,
        kBack
        ,kCount
    };

    inline BlendMode const BlendModeToEnum(std::string const& blendModeString_)
    {
        BlendMode blendMode = BlendMode::kCount;
        
        if      (blendModeString_ == "Opaque")         blendMode = BlendMode::kOpaque;
        else if (blendModeString_ == "AlphaBlend")     blendMode = BlendMode::kAlphaBlend;
        else if (blendModeString_ == "Additive")       blendMode = BlendMode::kAdditive;
        else if (blendModeString_ == "DependsModel")   blendMode = BlendMode::kDependsModel;
        else if (blendModeString_ == "Accumulation")   blendMode = BlendMode::kAccumulation;
        else if (blendModeString_ == "Revealage")      blendMode = BlendMode::kRevealage;

#ifdef _DEBUG

        ErrorMessageOutput::Assert::DetectError
        (
            blendMode != BlendMode::kCount, 
            blendModeString_ + "この文字列は対応してない(BlendMode::kCount)",
            "RenderStateComponent.h"
        );
#endif // _DEBUG

        return blendMode;
    }

    inline const std::string BlendModeToString(BlendMode mode_)
    {

#ifdef _DEBUG

        ErrorMessageOutput::Assert::DetectError
        (
            mode_ != BlendMode::kCount,
            "そいつぁ指定できねぇぜ(BlendMode::kCount)",
            "RenderStateComponent.h"
        );

#endif // _DEBUG

        std::string blendModeString = "";


        if      (mode_ == BlendMode::kOpaque)           blendModeString = "Opaque";
        else if (mode_ == BlendMode::kAlphaBlend)       blendModeString = "AlphaBlend";
        else if (mode_ == BlendMode::kAdditive)         blendModeString = "Additive";
        else if (mode_ == BlendMode::kDependsModel)     blendModeString = "DependsModel";
        else if (mode_ == BlendMode::kRevealage)        blendModeString = "Revealage";
        else if (mode_ == BlendMode::kAccumulation)     blendModeString = "Accumulation";


        return blendModeString;
    }

    inline D3D12_FILL_MODE Convert(FillMode fillMode_)
    {
        return (fillMode_ == FillMode::kSolid) ? D3D12_FILL_MODE_SOLID : D3D12_FILL_MODE_WIREFRAME;
    }

    inline std::string const& FillModeToString(FillMode mode_)
    {
#ifdef _DEBUG

        ErrorMessageOutput::Assert::DetectError
        (
            mode_ != FillMode::kCount,
            "そいつぁ指定できねぇぜ(FillMode::kCount)",
            "RenderStateComponent.h"
        );

#endif // _DEBUG

        static std::string fillModeStringTable[(UINT)FillMode::kCount]
        {
            "WireFrame",
            "Solid"
        };

        return fillModeStringTable[(UINT)mode_];
    }


    inline D3D12_CULL_MODE Convert(CullMode cullMode_)
    {
        D3D12_CULL_MODE cullMode = D3D12_CULL_MODE_BACK;

        if      (cullMode_ == CullMode::kFront) cullMode = D3D12_CULL_MODE_FRONT;
        else if (cullMode_ == CullMode::kNone)  cullMode = D3D12_CULL_MODE_NONE;

        return cullMode;
    }

    inline std::string const& CullModeToString(CullMode mode_)
    {
#ifdef _DEBUG

        ErrorMessageOutput::Assert::DetectError
        (
            mode_ != CullMode::kCount,
            "そいつぁ指定できねぇぜ(CullMode::kCount)",
            "RenderStateComponent.h"
        );

#endif // _DEBUG

        static std::string cullModeStringTable[(UINT)CullMode::kCount]
        {
            "None",
            "Front",
            "Back"
        };

        return cullModeStringTable[(UINT)mode_];
    }


}

