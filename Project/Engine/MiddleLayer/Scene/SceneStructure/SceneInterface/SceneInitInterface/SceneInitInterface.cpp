#include "SceneInitInterface.h"
#include "../../../Runtime/FrontlineSystems/SceneFrontlineSystems.h"


//外部
#include "../../../../../LowerLayer/Resource/Model/Runtime/FrontlineSystems/ModelFrontlineSystems.h"

#include "../../../../../LowerLayer/Resource/Material/Runtime/FrontSystems/MaterialFrontlineSystems.h"

#include "../../../../../LowerLayer/Resource/Camera/Runtime/CameraFrontlineSystems.h"

SceneInitInterface::SceneInitInterface
(
	CameraContext::FrontlineSystems& cameraSystems_,
	ModelContext::FrontlineSystems& modelSystems_,
	GameObjectContext::FrontlineSystems& objSystems_,
	MaterialContext::FrontlineSystems& materialSystems_,
	SceneContext::FrontlineSystems& sceneSystems_,
	LightContext::FrontlineSystems& lightSystems_
) 
{
	std::get<std::unique_ptr<SceneInitInterface::GameObject>>(systems) =
	std::make_unique<SceneInitInterface::GameObject>
	(
		cameraSystems_,
		modelSystems_,
		objSystems_,
		materialSystems_,
		lightSystems_
	);
	Logger::Log("Instantiate: SceneInitInterface::GameObject", "SceneInitInterface.cpp");

	std::get<std::unique_ptr<SceneInitInterface::FileLoad>>(systems) =
		std::make_unique<SceneInitInterface::FileLoad>(sceneSystems_);
	Logger::Log("Instantiate: SceneInitInterface::FileLoad", "SceneInitInterface.cpp");

}

SceneInitInterface::FileLoad::FileLoad(SceneContext::FrontlineSystems& sceneSystems_)
	:sceneSystems(sceneSystems_)
{

}

SceneInitInterface::GameObject::GameObject
(
	CameraContext::FrontlineSystems& cameraSystems_,
	ModelContext::FrontlineSystems& modelSystems_,
	GameObjectContext::FrontlineSystems& objSystems_,
	MaterialContext::FrontlineSystems& materialSystems_,
	LightContext::FrontlineSystems& lightSystems_
) :cameraSystems(cameraSystems_), modelSystems(modelSystems_),
objSystems(objSystems_), materialSystems(materialSystems_), lightSystems(lightSystems_)
{

}

[[nodiscard]] std::string SceneInitInterface::FileLoad::GetJsonFileName
(
	std::vector<std::string> const& subFolders_, 
	std::string const& fileName_
)const
{
	return sceneSystems.GetJsonFileName(subFolders_, fileName_);
}

[[nodiscard]] ReadNode SceneInitInterface::FileLoad::OpenReadNode
(
	std::string const& jsonFileName_,
	std::vector<std::string> const& nest_
)const
{
	return sceneSystems.OpenReadNode(jsonFileName_, nest_);
}

template<Model::MeshUpdateType meshUpdateType, Materials::UpdateType materialUpdateType>
std::vector<Model*> SceneInitInterface::GameObject::CreateModel
(
	std::string const& modelFileName_,
	std::vector<RenderState> const& modelRenderStates_,
	UINT const numCreate_,
	std::string const& modelName_
)
{
	//モデルを作成すると同時に、そのモデルのマテリアルのアドレスを更新タイプ別に回収する
	std::vector<Model*> models = modelSystems.CreateModel<meshUpdateType>
	(
		modelFileName_,
		modelRenderStates_,
		numCreate_,
		modelName_
	);

	for (auto* model : models)
	{
		auto materialsContainer = model->RefMaterialsContainer();
		for (auto& materials : materialsContainer)
		{
			materialSystems.CollectMaterialBatchFormat<materialUpdateType>(&materials);
		}
	}

	return models;

}





template
std::vector<Model*> SceneInitInterface::GameObject::CreateModel<Model::MeshUpdateType::kDynamic, Materials::UpdateType::kDynamic>
(
	std::string const& modelFileName_,
	std::vector<RenderState> const& modelRenderStates_,
	UINT const numCreate_,
	std::string const& modelName_
);
template
std::vector<Model*> SceneInitInterface::GameObject::CreateModel<Model::MeshUpdateType::kDynamic, Materials::UpdateType::kStatic>
(
	std::string const& modelFileName_,
	std::vector<RenderState> const& modelRenderStates_,
	UINT const numCreate_,
	std::string const& modelName_
);
template
std::vector<Model*> SceneInitInterface::GameObject::CreateModel<Model::MeshUpdateType::kStatic, Materials::UpdateType::kStatic>
(
	std::string const& modelFileName_,
	std::vector<RenderState> const& modelRenderStates_,
	UINT const numCreate_,
	std::string const& modelName_
);
template
std::vector<Model*> SceneInitInterface::GameObject::CreateModel<Model::MeshUpdateType::kStatic, Materials::UpdateType::kDynamic>
(
	std::string const& modelFileName_,
	std::vector<RenderState> const& modelRenderStates_,
	UINT const numCreate_,
	std::string const& modelName_
);
