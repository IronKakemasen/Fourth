#include "SceneRuntimeInterface.h"
#include "../../../../GameObject/GameObjectRuntime/GameObjFrontSystems/GameObjFrontlineSystems.h"


SceneRuntimeInterface::SceneRuntimeInterface
(
	CameraContext::FrontlineSystems& cameraSystems_,
	GameObjectContext::FrontlineSystems& gameObjSystems_
)
{
	std::get<std::unique_ptr<SceneRuntimeInterface::GameObject>>(systems) = 
		std::make_unique<GameObject>(gameObjSystems_);
	Logger::Log("Instantiate: GameObjectRuntimeInterface", "SceneRuntimeInterface.cpp");

	std::get<std::unique_ptr<SceneRuntimeInterface::Camera>>(systems) =
		std::make_unique<SceneRuntimeInterface::Camera>(cameraSystems_);
	Logger::Log("Instantiate: CameraRuntimeInterface", "SceneRuntimeInterface.cpp");

}

SceneRuntimeInterface::GameObject::GameObject(GameObjectContext::FrontlineSystems& gameObjSystems_)
	:gameObjSystems(gameObjSystems_)
{

}

SceneRuntimeInterface::Camera::Camera(CameraContext::FrontlineSystems& cameraSystems_)
	:cameraSystems(cameraSystems_)
{

}


[[nodiscard]] GameObjectBehavior* SceneRuntimeInterface::GameObject::FindAnObject(std::string const& objName_)
{
	return gameObjSystems.FindObjects(objName_)[0];
}
//複数バージョン
[[nodiscard]] std::vector<GameObjectBehavior*>& SceneRuntimeInterface::GameObject::FindObjects(std::string const& objName_)
{
	return gameObjSystems.FindObjects(objName_);
}

