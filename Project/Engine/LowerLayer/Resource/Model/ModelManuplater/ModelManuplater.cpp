#include "PreCompileHeader.h"
#include "ModelManuplater.h"
#include "../ModelStructure/Model.h"


//外部
#include "ImGuiInterface.h"

using namespace RenderStateComponent;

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
	auto& refTransforms = RefTransform(0);

	parent_.BeParent(&refTransforms);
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

			ImGuiInterface::TreePop();

			return;
		}

		//共通パラメーターのデバッグ
		DebugCommons();
		
		//サブメッシュ分含むマテリアルのコンテナ
		auto materialsContainer = RefMaterialsContainer();

		UINT cnt{};
		for (auto& materials : materialsContainer)
		{
			std::string treeName = "ModelIndex." + std::to_string(cnt++);

			if (ImGuiInterface::TreeNodeBool(treeName.c_str()))
			{
				DebugParams<Material::Type::kStandard>(materials);
				DebugParams<Material::Type::kGridLine>(materials);

				ImGuiInterface::TreePop();
			}
		}

		ImGuiInterface::TreePop();
	}

}



void ModelManuplater::DebugCommons()
{
    if (ImGuiInterface::TreeNodeBool("Basic Settings"))
    {
        ImGuiInterface::Checkbox
        (
            "IsVisible",
            model->changeableParams.isVisible
        );

        ImGuiInterface::TreePop();
    }

    ImGuiInterface::Separator();

    if (ImGuiInterface::TreeNodeBool("Related Render Passes"))
    {
        auto const& renderStates =
            model->modelDesc.WatchRenderStates();

        for (auto const& renderState : renderStates)
        {
            std::string const& passName =
                RenderPassComponent::PassString(renderState.pass);

            ImGuiInterface::BulletText(passName.c_str());
        }

        ImGuiInterface::TreePop();
    }

    ImGuiInterface::Separator();

    std::array<bool, (UINT)BlendMode::kDependsModel> availableBlendModes{};

    std::array<bool, Material::kNumParamExists> availableMaterials{};

    auto const& renderStates = model->modelDesc.WatchRenderStates();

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

    if (ImGuiInterface::TreeNodeBool("Blend Mode"))
    {
        ImGuiInterface::TextFormatable
        (
            "Current : %s",
            BlendModeToString(model->changeableParams.blendMode).c_str()
        );

        ImGuiInterface::Separator();

        for (UINT i = 0; i < (UINT)BlendMode::kDependsModel; ++i)
        {
            if (!availableBlendModes[i])
            {
                continue;
            }

            BlendMode blendMode = BlendMode(i);

            std::string blendModeName = BlendModeToString(blendMode);

            if 
            (
                ImGuiInterface::RadioButtonBool
                (
                    blendModeName.c_str(),
                    (int)model->changeableParams.blendMode,
                     (int)blendMode
                )
            )
            {
                model->ChangeBlendMode(blendMode);
            }
        }

        ImGuiInterface::TreePop();
    }

    ImGuiInterface::Separator();

    if (ImGuiInterface::TreeNodeBool("Material"))
    {
        ImGuiInterface::TextFormatable
        (
            "Current : %s",
            Material::MaterialString(model->changeableParams.materialType).c_str()
        );

        ImGuiInterface::Separator();

        for (UINT i = 0; i < Material::kNumParamExists; ++i)
        {
            if (!availableMaterials[i])
            {
                continue;
            }

            Material::Type materialType = Material::Type(i);

            std::string const& materialName =
                Material::MaterialString(materialType);

            if 
            (
                ImGuiInterface::RadioButtonBool
                (
                    materialName.c_str(),
                    (int)model->changeableParams.materialType,
                    (int)materialType
                )
            )
            {
                model->ChangeMaterialType(materialType);
            }
        }

        ImGuiInterface::TreePop();
    }

    ImGuiInterface::Separator();
}


template<>
void ModelManuplater::DebugParams<Material::Type::kStandard>(Materials& materials_)
{
	auto* standardGPU = materials_.GetPtr<Material::Type::kStandard>();
	if (!standardGPU) return;

	ImGuiInterface::Text("[StandardGPU]");

	ImGuiInterface::ColorEdit4("BaseColor", standardGPU->baseColor);
	ImGuiInterface::Slider("Roughness", standardGPU->roughness, 0.0f, 1.0f);
	ImGuiInterface::Slider("Metalic", standardGPU->metallic, 0.0f, 1.0f);
}

template<>
void ModelManuplater::DebugParams<Material::Type::kGridLine>(Materials& materials_)
{

	auto* gridLine = materials_.GetPtr<Material::Type::kGridLine>();
	if (!gridLine) return;

	ImGuiInterface::Text("[GridLine]");

	ImGuiInterface::ColorEdit4("GridColor", gridLine->gridColor);
	ImGuiInterface::ColorEdit4("BackGroundColor", gridLine->backgroundColor);
}



