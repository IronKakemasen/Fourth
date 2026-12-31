#include "PreCompileHeader.h"
#include "ModelManipulator.h"
#include "../../ModelStructure/Model.h"


//外部
#include "ImGuiInterface.h"
using namespace RenderStateComponent;


ModelManipulator::ModelManipulator()
{

}

void ModelManipulator::AddModel(Model* model_)
{
	targets.emplace_back(Target(model_));
}

void ModelManipulator::AddModels(std::vector<Model*>& models_)
{
	for (auto* model : models_)
	{
		targets.emplace_back(Target(model));
	}
}

ModelManipulator::Target& ModelManipulator::RefTarget(UINT index_)
{

#ifdef _DEBUG

	ErrorMessageOutput::Assert::DetectError
	(
		index_ < targets.size(),
		"ModelManipulator::RefTarget()で添え字オーバー",
		"ModelManipulator.cpp"
	);

#endif // _DEBUG

	return targets[index_];
}

void ModelManipulator::Target::FindParent(Transform& parent_)
{
	auto& refTransforms = RefTransform(0);
	parent_.BeParent(&refTransforms);
}

void ModelManipulator::Target::ChangeBlendMode(BlendMode dst_)
{
	assert(model);
	model->ChangeBlendMode(dst_);
}

void ModelManipulator::Target::ChangeMaterialType(Material::Type dst_)
{
	assert(model);
	model->ChangeMaterialType(dst_);
}

void ModelManipulator::Target::ChangeVisible(bool dst_)
{
	assert(model);
	model->ChangeVisible(dst_);
}

Materials& ModelManipulator::Target::RefMaterials(size_t index_)
{
	assert(model);
	return model->RefMaterials(index_);
}

std::span<Materials> ModelManipulator::Target::RefMaterialsContainer()
{
	assert(model);
	return model->RefMaterialsContainer();
}

Transform& ModelManipulator::Target::RefTransform(size_t index_)
{
	assert(model);
	return model->RefTransform(index_);
}

std::span<Transform> ModelManipulator::Target::RefTransforms()
{
	assert(model);
	return model->RefTransforms();
}

void ModelManipulator::Debug(GameObjectContextProof proof_)
{
	if (ImGuiInterface::TreeNodeBool("ModelManipulator"))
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
			std::string treeNameTarget = "Target[" + std::to_string(targetCnt++) + "]";
			if (ImGuiInterface::TreeNodeBool(treeNameTarget.c_str()))
			{
				target.model->Debug();
				ImGuiInterface::TreePop();
			}
		}

		ImGuiInterface::TreePop();
	}
}
