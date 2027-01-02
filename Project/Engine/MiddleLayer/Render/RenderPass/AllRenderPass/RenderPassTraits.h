#pragma once
#include "AllPassFwd.h"
#include "../../../../LowerLayer/RenderPassComponent.h"

namespace RenderPassTraits
{
	//クラスから名前と列挙型を
	template<typename PassType>
	struct PassClassTraits;

	template<>
	struct PassClassTraits<SceneOpaque>
	{
		static inline const std::string kName = "SceneOpaque";
		static constexpr RenderPassComponent::Pass kPassEnum = RenderPassComponent::Pass::kSceneOpaque;

	};

	template<>
	struct PassClassTraits<SceneCompositor>
	{
		static inline const std::string kName = "SceneCompositor";
		static constexpr RenderPassComponent::Pass kPassEnum = RenderPassComponent::Pass::kSceneCompositor;

	};

	template<>
	struct PassClassTraits<SceneTransparent>
	{
		static inline const std::string kName = "SceneTransparent";
		static constexpr RenderPassComponent::Pass kPassEnum = RenderPassComponent::Pass::kSceneTransparent;

	};



	//名前から列挙型を特定
	constexpr RenderPassComponent::Pass PassNameToPassType(std::string const& passName_)
	{
		RenderPassComponent::Pass pass = RenderPassComponent::Pass::kCount;

		if (passName_ == PassClassTraits<SceneOpaque>::kName)
		{
			pass = PassClassTraits<SceneOpaque>::kPassEnum;
		}
		else if (passName_ == PassClassTraits<SceneCompositor>::kName)
		{
			pass = PassClassTraits<SceneCompositor>::kPassEnum;
		}
		else if (passName_ == PassClassTraits<SceneTransparent>::kName)
		{
			pass = PassClassTraits<SceneTransparent>::kPassEnum;
		}


		ErrorMessageOutput::Assert::DetectError
		(
			pass != RenderPassComponent::Pass::kCount,
			passName_ + "こんなパスネームは存在しない",
			"RenderPassTraits.h"
		);

		return pass;
	}


	//列挙型からクラスを特定
    template<RenderPassComponent::Pass passType>
    struct PassTypeToPassClass;

	template<>
	struct PassTypeToPassClass<RenderPassComponent::Pass::kSceneOpaque>
	{
		using PassClass = SceneOpaque;
	};

	template<>
	struct PassTypeToPassClass<RenderPassComponent::Pass::kSceneCompositor>
	{
		using PassClass = SceneCompositor;
	};

	template<>
	struct PassTypeToPassClass<RenderPassComponent::Pass::kSceneTransparent>
	{
		using PassClass = SceneTransparent;
	};

}
