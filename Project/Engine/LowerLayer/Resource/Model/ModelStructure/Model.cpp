#include "PreCompileHeader.h"
#include "Model.h"


//外部
#include "ImGuiInterface.h"

namespace
{
	auto const fileName = "Model.cpp";
}

using namespace ProjectConfig::Render;

Model::Model
(
	const ModelDescription& modelDesc_,
	std::vector<Materials> materialsContainer_
) :modelDesc(modelDesc_)
{
	//変更可能描画コンポーネントの初期設定は添え字0番に
	changeableParams.blendMode = modelDesc_.WatchRenderStates()[0].blendModes[0];
	changeableParams.materialType = modelDesc_.WatchRenderStates()[0].materialTypes[0];
	changeableParams.materialsContainer = std::move(materialsContainer_);
	
	//サブメッシュ分のトランスフォームを確保
	auto const numMeshes = modelDesc_.WatchModelConstants().size();
	changeableParams.transforms.resize(numMeshes);
	
	//サブメッシュのペアレント化
	auto& mainTrans = changeableParams.transforms[0];
	for (size_t i = 1;i < numMeshes;++i)
	{
		mainTrans.BeParent(&changeableParams.transforms[i]);
	}
}

void Model::ChangeBlendMode(RenderStateComponent::BlendMode dst_)
{
	bool hasConfigured{};
	
	//そもそもこのコンポーネントパターンを構築しているか
	for (auto const& renderState : WatchRenderStates())
	{
		for (auto const blendMode : renderState.blendModes)
		{
			if (dst_ == blendMode)
			{
				hasConfigured = true;
				break;
			}
		}
	}

	ErrorMessageOutput::Assert::DetectError
	(
		hasConfigured,
		WatchName() + "に設定していないblendModeへの変更を検知",
		fileName
	);

	changeableParams.blendMode = dst_;
}

void Model::ChangeVisible(bool dst_)
{
	changeableParams.isVisible = dst_;
}

void Model::ChangeMaterialType(Material::Type dst_)
{
	bool hasConfigured{};
	//そもそもこのコンポーネントパターンを構築しているか
	for (auto const& renderState : WatchRenderStates())
	{
		for (auto const materialType : renderState.materialTypes)
		{
			if (dst_ == materialType)
			{
				hasConfigured = true;
				break;
			}
		}
	}

	ErrorMessageOutput::Assert::DetectError
	(
		hasConfigured,
		WatchName() + "に設定していないMaterialTypeへの変更を検知",
		fileName
	);

	changeableParams.materialType = dst_;
}

void Model::Debug()
{
	auto const& renderStates = modelDesc.WatchRenderStates();
	
	ImGuiInterface::Checkbox("IsVisible", changeableParams.isVisible);
	ImGuiInterface::Text("Related Render Passes");
	
	for (auto const& renderState : renderStates)
	{
		std::string const& passName = RenderPassComponent::PassString(renderState.pass);
		ImGuiInterface::BulletText(passName.c_str());
	}
	
	ImGuiInterface::Separator();
	ImGuiInterface::Separator();
	
	std::array<bool, (UINT)RenderStateComponent::BlendMode::kDependsModel> availableBlendModes{};
	std::array<bool, Material::kNumParamExists> availableMaterials{};
	
	for (auto const& renderState : renderStates)
	{
		//利用可能なブレンドモードのフラグを立てる
		for (auto blendMode : renderState.blendModes)
		{
			availableBlendModes[(UINT)blendMode] = true;
		}
		//利用可能なマテリアルバージョン
		for (auto materialType : renderState.materialTypes)
		{
			availableMaterials[(UINT)materialType] = true;
		}
	}

	if (ImGuiInterface::TreeNodeBool("Scene Rendering Blend Mode"))
	{
		for (UINT i = 0; i < (UINT)RenderStateComponent::BlendMode::kDependsModel; ++i)
		{
			if (!availableBlendModes[i])
			{
				continue;
			}

			RenderStateComponent::BlendMode blendMode = RenderStateComponent::BlendMode(i);
			std::string blendModeName = RenderStateComponent::BlendModeToString(blendMode);
			
			if
			(
				ImGuiInterface::RadioButtonBool
				(
					blendModeName.c_str(),
					(int)changeableParams.blendMode,
					(int)blendMode
				)
			)
			{
				ChangeBlendMode(blendMode);
			}
		}

		ImGuiInterface::TreePop();
	}

	if (ImGuiInterface::TreeNodeBool("Rendering Material"))
	{
		for (UINT i = 0; i < Material::kNumParamExists; ++i)
		{
			if (!availableMaterials[i])
			{
				continue;
			}

			Material::Type materialType = Material::Type(i);
			
			std::string const& materialName = Material::MaterialString(materialType);
			if
			(
				ImGuiInterface::RadioButtonBool
				(
					materialName.c_str(),
					(int)changeableParams.materialType,
					(int)materialType
				)
			)
			{
				ChangeMaterialType(materialType);
			}
		}

		ImGuiInterface::TreePop();
	}

	//サブメッシュ分含むマテリアルのパラメーター
	UINT cnt{};
	for (auto& materials : changeableParams.materialsContainer)
	{
		std::string treeName = (cnt == 0) ? std::string("Main") : "Sub." + std::to_string(cnt);
		
		cnt++;
		if (ImGuiInterface::TreeNodeBool(treeName.c_str()))
		{
			materials.Debug();
			ImGuiInterface::TreePop();
		}
	}
}
