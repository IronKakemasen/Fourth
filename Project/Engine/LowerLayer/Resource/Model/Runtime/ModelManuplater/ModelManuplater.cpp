#include "PreCompileHeader.h"
#include "ModelManuplater.h"
#include "../../ModelStructure/Model.h"


//外部
#include "ImGuiInterface.h"

using namespace RenderStateComponent;

ModelManuplater::ModelManuplater()
{

}

void ModelManuplater::AddModel(Model* model_)
{
    targets.emplace_back(model_);
}


ModelManuplater::Target& ModelManuplater::RefTarget(UINT index_)
{
#ifdef _DEBUG

    ErrorMessageOutput::Assert::DetectError
    (
        index_ < targets.size(),
        "ModelManuplater::RefTarget()で添え字オーバー",
        "ModelManuplater.cpp"
    );

#endif // _DEBUG

    return targets[index_];
}

void ModelManuplater::Target::SetModel(Model* model_)
{
	assert(model_);

	model = model_;
}


void ModelManuplater::Target::FindParent(Transform& parent_)
{
	auto& refTransforms = RefTransform(0);

	parent_.BeParent(&refTransforms);
}

void ModelManuplater::Target::ChangeBlendMode(RenderStateComponent::BlendMode dst_)
{
	assert(model);

	model->ChangeBlendMode(dst_);
}

void ModelManuplater::Target::ChangeMaterialType(Material::Type dst_)
{
	assert(model);

	model->ChangeMaterialType(dst_);
}

void ModelManuplater::Target::ChangeVisible(bool dst_)
{
	assert(model);

	model->ChangeVisible(dst_);
}

Materials& ModelManuplater::Target::RefMaterials(size_t index_)
{
	assert(model);

	return model->RefMaterials(index_);
}

std::span<Materials> ModelManuplater::Target::RefMaterialsContainer()
{
	assert(model);

	return model->RefMaterialsContainer();
}

Transform& ModelManuplater::Target::RefTransform(size_t index_)
{
	assert(model);

	return model->RefTransform(index_);
}

std::span<Transform> ModelManuplater::Target::RefTransforms()
{
	assert(model);

	return model->RefTransforms();
}


void ModelManuplater::Debug(GameObjectContextProof proof_)
{
	if (ImGuiInterface::TreeNodeBool("ModelManuplater"))
	{
		//操作対象のモデルを所持していなかったらリターン
		if (targets.empty())
		{
			ImGuiInterface::Text("No Model Have been Set");

			ImGuiInterface::TreePop();

			return;
		}

        UINT targetCnt{};
        for (auto& target : targets)
        {
            std::string treeNameTarget = ("Target[" + std::to_string(targetCnt++) + "]").c_str();

            if (ImGuiInterface::TreeNodeBool(treeNameTarget.c_str()))
            {
                //共通パラメーターのデバッグ
                DebugCommons(target.model);

                //サブメッシュ分含むマテリアルのコンテナ
                auto materialsContainer = target.model->RefMaterialsContainer();

                UINT cnt{};
                for (auto& materials : materialsContainer)
                {
                    std::string treeName{};

                    if (cnt == 0)treeName = "Main";
                    else treeName = "Sub." + std::to_string(cnt);

                    cnt++;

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

		ImGuiInterface::TreePop();
	}

}



void ModelManuplater::DebugCommons(Model* dst_)
{
    auto const& renderStates = dst_->modelDesc.WatchRenderStates();

    ImGuiInterface::Checkbox
    (
        "IsVisible",
        dst_->changeableParams.isVisible
    );

    ImGuiInterface::Text("Related Render Passes");

    for (auto const& renderState : renderStates)
    {
        std::string const& passName = RenderPassComponent::PassString(renderState.pass);

        ImGuiInterface::BulletText(passName.c_str());
    }

    ImGuiInterface::Separator();
    ImGuiInterface::Separator();

    std::array<bool, (UINT)BlendMode::kDependsModel> availableBlendModes{};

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
                    (int)dst_->changeableParams.blendMode,
                     (int)blendMode
                )
            )
            {
                dst_->ChangeBlendMode(blendMode);
            }
        }

        ImGuiInterface::TreePop();
    }


    if (ImGuiInterface::TreeNodeBool("Scene Rendering Material"))
    {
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
                    (int)dst_->changeableParams.materialType,
                    (int)materialType
                )
            )
            {
                dst_->ChangeMaterialType(materialType);
            }
        }

        ImGuiInterface::TreePop();
    }

}


template<>
void ModelManuplater::DebugParams<Material::Type::kStandard>(Materials& materials_)
{
	auto* standardGPU = materials_.GetPtr<Material::Type::kStandard>();
	if (!standardGPU) return;

	ImGuiInterface::BulletText("[StandardGPU]");

	ImGuiInterface::ColorEdit4("BaseColor", standardGPU->baseColor);
	ImGuiInterface::Slider("Roughness", standardGPU->roughness, 0.0f, 1.0f);
	ImGuiInterface::Slider("Metalic", standardGPU->metallic, 0.0f, 1.0f);
}

template<>
void ModelManuplater::DebugParams<Material::Type::kGridLine>(Materials& materials_)
{

	auto* gridLine = materials_.GetPtr<Material::Type::kGridLine>();
	if (!gridLine) return;

	ImGuiInterface::BulletText("[GridLine]");

	ImGuiInterface::ColorEdit4("GridColor", gridLine->gridColor);
	ImGuiInterface::ColorEdit4("BackGroundColor", gridLine->backgroundColor);
}



