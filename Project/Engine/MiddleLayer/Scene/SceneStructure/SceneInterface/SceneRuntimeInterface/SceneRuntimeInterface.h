#pragma once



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
		kCamera
	};

	SceneRuntimeInterface
	(
		CameraContext::FrontlineSystems& cameraSystems_,
		GameObjectContext::FrontlineSystems& gameObjSystems_
	);

	template<SystemTag tag>
	auto& RefSystem()
	{
		return *std::get<std::unique_ptr<typename TagTraits<tag>::ClassType>>(systems);
	}

private:

	struct GameObject
	{
		GameObject(GameObjectContext::FrontlineSystems& gameObjSystems_);

		//オブジェを名前から検索する
		//単一バージョン
		GameObjectBehavior* FindAnObject(std::string const& objName_);
		//複数バージョン
		std::vector<GameObjectBehavior*>& FindObjects(std::string const& objName_);

	private:
		GameObjectContext::FrontlineSystems& gameObjSystems;
	};

	struct Camera
	{
		Camera(CameraContext::FrontlineSystems& cameraSystems_);

	private:
		CameraContext::FrontlineSystems& cameraSystems;

		//カメラ切り替えコマンドを返す
		//ゲームオブジェクトが好きなタイミングでカメラを切り替えられるように
		template<StructuredBufferCameraData::SocketTag dstSocket>
		[[nodiscard]] CameraContext::FrontlineSystems::CmdConnectCamera<dstSocket> GetCmdConnectCamera()
		{
			return cameraSystems.GetCmdConnectCamera<dstSocket>();
		}

	};

	template<SystemTag tag>
	struct TagTraits;

	std::tuple
	<
		std::unique_ptr<Camera>,
		std::unique_ptr<GameObject>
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
