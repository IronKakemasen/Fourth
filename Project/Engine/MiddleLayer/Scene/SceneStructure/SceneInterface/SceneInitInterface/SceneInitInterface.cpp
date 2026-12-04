#include "SceneInitInterface.h"



//外部
#include "../../../../../LowerLayer/Resource/Model/ModelContextRuntime/ModelFrontlineSystems/ModelFrontlineSystems.h"

#include "../../../../../LowerLayer/Resource/Material/MaterialRuntime/MaterialFrontlineSystems/MaterialFrontlineSystems.h"

#include "../../../../../LowerLayer/Resource/Camera/CameraContextRuntime/CameraFrontlineSystems.h"

SceneInitInterface::SceneInitInterface
(
	CameraContext::FrontlineSystems& cameraSystems_,
	ModelContext::FrontlineSystems& modelSystems_,
	GameObjectContext::FrontlineSystems& objSystems_,
	MaterialContext::FrontlineSystems& materialSystems_
) 
{
	std::get<std::unique_ptr<SceneInitInterface::GameObject>>(systems) =
	std::make_unique<SceneInitInterface::GameObject>
	(
		cameraSystems_,
		modelSystems_,
		objSystems_,
		materialSystems_
	);
	Logger::Log("Instantiate: SceneInitInterface::GameObject", "SceneInitInterface.cpp");

}


SceneInitInterface::GameObject::GameObject
(
	CameraContext::FrontlineSystems& cameraSystems_,
	ModelContext::FrontlineSystems& modelSystems_,
	GameObjectContext::FrontlineSystems& objSystems_,
	MaterialContext::FrontlineSystems& materialSystems_
) :cameraSystems(cameraSystems_), modelSystems(modelSystems_),
objSystems(objSystems_), materialSystems(materialSystems_)
{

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
