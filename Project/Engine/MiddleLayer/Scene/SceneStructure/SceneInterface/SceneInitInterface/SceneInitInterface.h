#pragma once


//外部
#include "../../../../../LowerLayer/Resource/Model/ModelContext.h"
#include "../../../../../LowerLayer/Resource/Model/ModelStructure/Model.h"

#include "../../../../../LowerLayer/Resource/Material/MaterialContext.h"
#include "../../../../../LowerLayer/Resource/Material/Materials/Materials.h"

#include "../../../../../LowerLayer/Resource/Camera/CameraContextRuntime/CameraFrontlineSystems.h"

#include "../../../../GameObject/GameObjectRuntime/GameObjFrontSystems/GameObjFrontlineSystems.h"


class SceneInitInterface
{
public:
	SceneInitInterface
	(
		CameraContext::FrontlineSystems& cameraSystems_,
		ModelContext::FrontlineSystems& modelSystems_,
		GameObjectContext::FrontlineSystems& objSystems_,
		MaterialContext::FrontlineSystems& materialSystems_
	);

	enum class SystemTag
	{
		kGameObject

	};

	template<SystemTag tag>
	auto& RefSystem()
	{
		return *std::get<std::unique_ptr<typename TagTraits<tag>::ClassType>>(systems);
	}

private:

	struct GameObject
	{
		GameObject
		(
			CameraContext::FrontlineSystems& cameraSystems_,
			ModelContext::FrontlineSystems& modelSystems_,
			GameObjectContext::FrontlineSystems& objSystems_,
			MaterialContext::FrontlineSystems& materialSystems_
		);

		//モデル作成し、そのポインタを返す。
		template<Model::MeshUpdateType meshUpdateType, Materials::UpdateType materialUpdateType>
		std::vector<Model*> CreateModel
		(
			std::string const& modelFileName_,
			std::vector<RenderState> const& modelRenderStates_,
			UINT const numCreate_,
			std::string const& modelName_ = "nameLess"
		);

		//ゲームオブジェクトにシステムをアタッチする
		template<typename SystemType>
		SystemType& AttachSystem(GameObjectBehavior& obj_)
		{
			return objSystems.AttachSystem<SystemType>(obj_);
		}

	private:

		CameraContext::FrontlineSystems& cameraSystems;
		ModelContext::FrontlineSystems& modelSystems;
		GameObjectContext::FrontlineSystems& objSystems;
		MaterialContext::FrontlineSystems& materialSystems;
	};

	template<SystemTag tag>
	struct TagTraits;

	std::tuple
	<
		std::unique_ptr<GameObject>
	> systems;

};


template<>
struct SceneInitInterface::TagTraits<SceneInitInterface::SystemTag::kGameObject>
{
	using ClassType = GameObject;
};
