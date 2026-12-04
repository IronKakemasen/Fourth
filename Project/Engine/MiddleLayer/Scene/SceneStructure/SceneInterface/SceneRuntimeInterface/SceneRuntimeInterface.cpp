#include "SceneRuntimeInterface.h"
#include "../../../../GameObject/GameObjectRuntime/GameObjFrontSystems/GameObjFrontlineSystems.h"


SceneRuntimeInterface::SceneRuntimeInterface
(
	CameraContext::FrontlineSystems& cameraSystems_,
	GameObjectContext::FrontlineSystems& gameObjSystems_
) : cameraSystems(cameraSystems_)
{
	gameObject = std::make_unique<GameObject>(gameObjSystems_);
	Logger::Log("Instantiate: GameObjectRuntimeInterface", "SceneRuntimeInterface.cpp");
}

SceneRuntimeInterface::GameObject::GameObject(GameObjectContext::FrontlineSystems& gameObjSystems_)
	:gameObjSystems(gameObjSystems_)
{

}

SceneRuntimeInterface::GameObject& SceneRuntimeInterface::RefSystemAboutGameObject()
{
	return *gameObject;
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

