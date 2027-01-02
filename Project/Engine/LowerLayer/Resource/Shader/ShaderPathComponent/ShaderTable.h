#pragma once
#include "ShaderPathComponent.h"
#include "../../../RenderPassComponent.h"
#include "../../../../../Assets/Shared/Material.h"

///MeshType X Pass = MeshShader
///MaterialType X Pass = PixelShader

namespace ShaderTable
{
	inline std::string const GetMeshShader(RenderPassComponent::Pass pass_, ShaderPathComponent::MeshType meshType_)
	{
		std::string meshShader;

		switch (pass_)
		{
		case RenderPassComponent::Pass::kSceneOpaque:

			if (meshType_ == ShaderPathComponent::MeshType::kStatic)meshShader = "StaticMS";

			break;

		case RenderPassComponent::Pass::kSceneTransparent:

			if (meshType_ == ShaderPathComponent::MeshType::kStatic)meshShader = "StaticMS";

			break;


		default:

			ErrorMessageOutput::Assert::OutputError
			(
				"指定したRenderPassもしかしてオフスク用じゃない？(メッシュシェーダ)",
				"ShaderTable.h"
			);

			break;
		}

#ifdef _DEBUG

		ErrorMessageOutput::Assert::DetectError
		(
			meshShader.size() > 0,
			"shaderTableにて設定外の組み合わせがきた(メッシュシェーダ)",
			"ShaderTable.h"
		);

#endif // _DEBUG

		return meshShader;
	}

	inline std::optional<std::string> const GetPixelShader(RenderPassComponent::Pass pass_, Material::Type materialType_)
	{
		std::optional<std::string> pixelShader;

		switch (pass_)
		{
		case RenderPassComponent::Pass::kSceneOpaque:

			if (materialType_ == Material::Type::kStandard)pixelShader = "StandardPS";
			else if (materialType_ == Material::Type::kGridLine) pixelShader = "FilteredGridPS";

			break;

		case RenderPassComponent::Pass::kSceneTransparent:

			if (materialType_ == Material::Type::kTransparent) pixelShader = "TransparentStandardPS";

			break;

		default:


			ErrorMessageOutput::Assert::OutputError
			(
				"指定したRenderPassもしかしてオフスク用じゃない？(ピクセルシェーダ)",
				"ShaderTable.h"
			);

			break;
		}

		return pixelShader;
	}
}