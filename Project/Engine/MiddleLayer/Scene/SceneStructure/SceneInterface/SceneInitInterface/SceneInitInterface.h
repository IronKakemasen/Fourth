#pragma once
#include "../../../SceneContext.h"

//外部
#include "../../../../../LowerLayer/Resource/Model/ModelContext.h"
#include "../../../../../LowerLayer/Resource/Model/ModelStructure/Model.h"

#include "../../../../../LowerLayer/Resource/Material/MaterialContext.h"
#include "../../../../../LowerLayer/Resource/Material/Materials/Materials.h"

#include "../../../../../LowerLayer/Resource/Camera/CameraContext.h"

#include "../../../../GameObject/Runtime/FrontSystems/GameObjFrontlineSystems.h"

#include "../../../../../LowerLayer/Resource/Light/Runtime/FrontlineSystems/LightFrontlineSystems.h"

class SceneInitInterface
{
public:

	SceneInitInterface
	(
		CameraContext::FrontlineSystems& cameraSystems_,
		ModelContext::FrontlineSystems& modelSystems_,
		GameObjectContext::FrontlineSystems& objSystems_,
		MaterialContext::FrontlineSystems& materialSystems_,
		SceneContext::FrontlineSystems& sceneSystems_,
		LightContext::FrontlineSystems& lightSystems_
	);

	//触りやすいようにタグを定義
	enum class SystemTag
	{
		kGameObject,
		kFileLoad

	};

	template<SystemTag tag>
	auto& RefSystem()
	{
		return *std::get<std::unique_ptr<typename TagTraits<tag>::ClassType>>(systems);
	}

private:

	class FileLoad
	{
	public:

		FileLoad(SceneContext::FrontlineSystems& sceneSystems_);

		//読み込む対象のジェーソンファイルのサブフォルダとファイル名を引数へ
		//戻り値をOpenReadNode()にいれてください
		std::string GetJsonFileName(std::vector<std::string> const& subFolders_, std::string const& fileName_)const;
		//対象のジェーソンファイルからnest_分掘ったノードを返します。
		ReadNode OpenReadNode(std::string const& jsonFileName_, std::vector<std::string> const& nest_ = {})const;

	private:
		SceneContext::FrontlineSystems& sceneSystems;

	};

	class GameObject
	{
	public:

		GameObject
		(
			CameraContext::FrontlineSystems& cameraSystems_,
			ModelContext::FrontlineSystems& modelSystems_,
			GameObjectContext::FrontlineSystems& objSystems_,
			MaterialContext::FrontlineSystems& materialSystems_,
			LightContext::FrontlineSystems& lightSystems_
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

		//ライトを作成し、そのポインタを返す
		template<Light::Type type>
		auto* CreateLight(std::string const& name_ = "light")
		{
			return lightSystems.CreateLight<type>(name_);
		}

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
		LightContext::FrontlineSystems& lightSystems;
	};

	template<SystemTag tag>
	struct TagTraits;

	std::tuple
	<
		std::unique_ptr<GameObject>,
		std::unique_ptr<FileLoad>
	> systems;

};

template<>
struct SceneInitInterface::TagTraits<SceneInitInterface::SystemTag::kGameObject>
{
	using ClassType = GameObject;
};

template<>
struct SceneInitInterface::TagTraits<SceneInitInterface::SystemTag::kFileLoad>
{
	using ClassType = FileLoad;
};
