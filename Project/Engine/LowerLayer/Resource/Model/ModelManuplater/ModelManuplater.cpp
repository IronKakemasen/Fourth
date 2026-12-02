#include "PreCompileHeader.h"
#include "ModelManuplater.h"
#include "../ModelStructure/Model.h"


//外部
#include "ImGuiInterface.h"


ModelManuplater::ModelManuplater()
{

}

void ModelManuplater::SetModel(Model* model_)
{
	assert(model_);

	model = model_;
}


void ModelManuplater::FindParent(Transform& parent_)
{
	auto refTransforms = RefTransforms();
	for (auto& transform : refTransforms)
	{
		parent_.BeParent(&transform);
	}
}

void ModelManuplater::ChangeBlendMode(RenderStateComponent::BlendMode dst_)
{
	assert(model);

	model->ChangeBlendMode(dst_);
}

void ModelManuplater::ChangeMaterialType(Material::Type dst_)
{
	assert(model);

	model->ChangeMaterialType(dst_);
}

void ModelManuplater::ChangeVisible(bool dst_)
{
	assert(model);

	model->ChangeVisible(dst_);
}

Materials& ModelManuplater::RefMaterials(size_t index_)
{
	assert(model);

	return model->RefMaterials(index_);
}

std::span<Materials> ModelManuplater::RefMaterialsContainer()
{
	assert(model);

	return model->RefMaterialsContainer();
}

Transform& ModelManuplater::RefTransform(size_t index_)
{
	assert(model);

	return model->RefTransform(index_);
}

std::span<Transform> ModelManuplater::RefTransforms()
{
	assert(model);

	return model->RefTransforms();
}


void ModelManuplater::Debug(GameObjectContextProof proof_)
{
	if (ImGuiInterface::TreeNodeBool("ModelManuplater"))
	{
		//操作対象のモデルを所持していなかったらリターン
		if (!model)
		{
			ImGuiInterface::Text("No Model Have been Set");
			return;
		}

		ImGuiInterface::Checkbox("IsVisible", model->changeableParams.isVisible);
		
		//サブメッシュ分含むマテリアルのコンテナ
		auto materialsContainer = RefMaterialsContainer();

		UINT cnt{};
		for (auto& materials : materialsContainer)
		{
			std::string treeName = "No." + std::to_string(cnt);

			if (ImGuiInterface::TreeNodeBool(treeName.c_str()))
			{
				auto* standardGPU = materials.GetPtr<Material::Type::kStandard>();
				auto* gridLine = materials.GetPtr<Material::Type::kGridLine>();

				if (standardGPU)
				{
					ImGuiInterface::ColorEdit4("BaseColor", standardGPU->baseColor);
					ImGuiInterface::Slider("Roughness", standardGPU->roughness, 0.0f, 1.0f);
					ImGuiInterface::Slider("Metalic", standardGPU->metallic, 0.0f, 1.0f);
				}


				if (gridLine)
				{
					ImGuiInterface::ColorEdit4("GridColor", gridLine->gridColor);
					ImGuiInterface::ColorEdit4("BackGroundColor", gridLine->backgroundColor);
				}

				ImGuiInterface::TreePop();
			}
		}

		ImGuiInterface::TreePop();
	}

}