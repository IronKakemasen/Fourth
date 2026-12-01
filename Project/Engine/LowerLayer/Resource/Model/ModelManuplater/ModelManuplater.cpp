#include "PreCompileHeader.h"
#include "ModelManuplater.h"
#include "../ModelStructure/Model.h"



ModelManuplater::ModelManuplater()
{

}

void ModelManuplater::SetModel(Model* model_)
{
	assert(model_);

	model = model_;
}

void ModelManuplater::BeChild(Transform& parent_)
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
