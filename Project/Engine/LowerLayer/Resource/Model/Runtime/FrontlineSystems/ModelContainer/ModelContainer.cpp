#include "PreCompileHeader.h"
#include "ModelContainer.h"
#include "ModelSeparator/ModelSeparator.h"

namespace
{
	auto const fileName = "ModelContainer.cpp";
}

ModelContext::FrontlineSystems::ModelContainer::ModelContainer(NexusFieldProof proof_)
{

}

ModelContext::FrontlineSystems::ModelContainer::~ModelContainer()
{

}

void ModelContext::FrontlineSystems::ModelContainer::SeparateModels(Local_InitLicence licence_)
{
	ModelSeparator modelSeparator;

	separatedByRenderState = modelSeparator.SeparateAllModels(container);

	Logger::Log("Model Separating comp", fileName);
}

template<Model::MeshUpdateType type>
void ModelContext::FrontlineSystems::ModelContainer::Add(Local_InitLicence licence_, std::unique_ptr<Model>&& model_)
{
	auto* model = container.emplace_back(std::move(model_)).get();
	//Static/Dynamic別で仕分ける
	separatedByModelType[UINT(type)].emplace_back(model);

#ifdef _DEBUG

	if constexpr (type == Model::MeshUpdateType::kStatic)
	{
		Logger::Log("Add: " + model->WatchName() + "to Static Container", fileName);
	}
	else if constexpr (type == Model::MeshUpdateType::kDynamic)
	{
		Logger::Log("Add: " + model->WatchName() + "to Dynamic Container", fileName);
	}

#endif // _DEBUG

#ifndef NDEBUG

	auto const& name = model->WatchName();
	RegisterModelPtr(name.empty() ? "Model" : name, model);

#endif // !NDEBUG


}

template<Model::MeshUpdateType type>
std::vector<Model*>& ModelContext::FrontlineSystems::ModelContainer::RefSeparatedByModelType()
{
	return separatedByModelType[UINT(type)];
}

template<Model::MeshUpdateType type>
std::vector<Model*> const& ModelContext::FrontlineSystems::ModelContainer::WatchSeparatedByModelType()const
{
	return separatedByModelType[UINT(type)];
}

#ifndef NDEBUG

std::map<std::string, Model*>& ModelContext::FrontlineSystems::ModelContainer::RefModelMapForDebug()
{
	return modelMapForDebug;
}


void ModelContext::FrontlineSystems::ModelContainer::RegisterModelPtr
(
	std::string const& name_,
	Model* model_
)
{
	std::string nameCnv = name_ + "[" + std::to_string(modelMapForDebug.size()) + "]";

	modelMapForDebug[nameCnv] = model_;
}

#endif // !NDEBUG




template
void ModelContext::FrontlineSystems::ModelContainer::Add<Model::MeshUpdateType::kStatic>(Local_InitLicence licence_, std::unique_ptr<Model>&& model_);
template
void ModelContext::FrontlineSystems::ModelContainer::Add<Model::MeshUpdateType::kDynamic>(Local_InitLicence licence_, std::unique_ptr<Model>&& model_);

template
std::vector<Model*>& ModelContext::FrontlineSystems::ModelContainer::RefSeparatedByModelType < Model::MeshUpdateType::kStatic >();
template
std::vector<Model*>& ModelContext::FrontlineSystems::ModelContainer::RefSeparatedByModelType  < Model::MeshUpdateType::kDynamic >();


template
std::vector<Model*> const& ModelContext::FrontlineSystems::ModelContainer::WatchSeparatedByModelType < Model::MeshUpdateType::kStatic >()const;
template
std::vector<Model*> const& ModelContext::FrontlineSystems::ModelContainer::WatchSeparatedByModelType < Model::MeshUpdateType::kDynamic >()const;

