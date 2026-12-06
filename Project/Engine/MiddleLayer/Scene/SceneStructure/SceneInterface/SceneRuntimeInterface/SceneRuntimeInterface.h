#pragma once
#include "../../../SceneContext.h"


//外部
#include "../../../../../LowerLayer/Resource/Camera/CameraContextRuntime/CameraFrontlineSystems.h"

#include "../../../../GameObject/GameObjectContext.h"

class GameObjectBehavior;

class SceneRuntimeInterface
{
public:

	enum class SystemTag
	{
		kGameObject,
		kCamera,
		kScene
	};

	SceneRuntimeInterface
	(
		CameraContext::FrontlineSystems& cameraSystems_,
		GameObjectContext::FrontlineSystems& gameObjSystems_,
		SceneContext::FrontlineSystems& sceneSystems_
	);

	template<SystemTag tag>
	auto& RefSystem()
	{
		return *std::get<std::unique_ptr<typename TagTraits<tag>::ClassType>>(systems);
	}

private:

	class Scene
	{
	public:

		Scene(SceneContext::FrontlineSystems& sceneSystems_);

		//シーンを切り替える
		void ChangeScene(std::string const& sceneName_);

	private:

		SceneContext::FrontlineSystems& sceneFrontlineSystems;
	};

	class GameObject
	{
	public:

		GameObject(GameObjectContext::FrontlineSystems& gameObjSystems_);

		//オブジェを名前から検索する
		//単一バージョン(ぶっちゃけイランと思うが)
		GameObjectBehavior* FindAnObject(std::string const& objName_);
		//複数バージョン
		std::vector<GameObjectBehavior*>& FindObjects(std::string const& objName_);

	private:
		GameObjectContext::FrontlineSystems& gameObjSystems;
	};

	class Camera
	{
	public:

		Camera(CameraContext::FrontlineSystems& cameraSystems_);

		//カメラを目的のソケットへ接続する
		template<StructuredBufferCameraData::SocketTag dstSocket>
		void ConnectCameraToSocket(std::string const& cameraName_)
		{
			cameraSystems.ConnectCameraToSocket<dstSocket>(cameraName_);
		}

	private:

		CameraContext::FrontlineSystems& cameraSystems;
	};

	template<SystemTag tag>
	struct TagTraits;

	std::tuple
	<
		std::unique_ptr<Camera>,
		std::unique_ptr<GameObject>,
		std::unique_ptr<Scene>
	> systems;

};

template<>
struct SceneRuntimeInterface::TagTraits<SceneRuntimeInterface::SystemTag::kGameObject>
{
	using ClassType = GameObject;
};

template<>
struct SceneRuntimeInterface::TagTraits<SceneRuntimeInterface::SystemTag::kCamera>
{
	using ClassType = Camera;
};

template<>
struct SceneRuntimeInterface::TagTraits<SceneRuntimeInterface::SystemTag::kScene>
{
	using ClassType = Scene;
};
