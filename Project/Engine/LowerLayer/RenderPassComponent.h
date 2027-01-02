#pragma once

namespace RenderPassComponent  
{
	///RenderPathを構成する各ステージ
    ///PSOを一意に決定するため、Pass生成でクラスを紐づけるために利用
    ///これにバッファの情報から深度テスト方法などの情報が詰まってるといっていい
	enum class Pass
	{
		kSceneOpaque,
        kSceneTransparent,
        kSceneCompositor,


		
		kCount
	};

    enum class DepthEnable
    {
        kDisable,
        kEnable
        , kCount
    };

    enum class DepthTest
    {
        kLessEqual,
        kGreaterEqual
        ,kCount
    };

    inline std::string const& PassString(Pass pass_)
    {
#ifdef _DEBUG

        ErrorMessageOutput::Assert::DetectError
        (
            pass_ != Pass::kCount,
            "Pass::kCountは選択できない",
            "RenderPassComponent.h"
        );

#endif // _DEBUG

        static std::string stringTable[(UINT)Pass::kCount]
        {
            "SceneOpaque",
            "SceneTransparent",
            "SceneCompositor"
        };

        return stringTable[(UINT)pass_];
    }


    inline const D3D12_COMPARISON_FUNC Convert(DepthTest depthTest_)
    {
        return (depthTest_ == DepthTest::kGreaterEqual) ? D3D12_COMPARISON_FUNC_GREATER_EQUAL : D3D12_COMPARISON_FUNC_LESS_EQUAL;
    }

    inline std::string const& DepthTestString(DepthTest depthTest_)
    {
#ifdef _DEBUG

        ErrorMessageOutput::Assert::DetectError
        (
            depthTest_ != DepthTest::kCount,
            "DepthTest::kCountは選択できない",
            "RenderPassComponent.h"
        );

#endif // _DEBUG

        static std::string stringTable[(UINT)DepthTest::kCount]
        {
            "LessEqual",
            "GreaterEqual"
        };

        return stringTable[(UINT)depthTest_];
    }
}

