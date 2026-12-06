#include "SceneRuntimeInterface.h"
#include "../../../SceneContextRuntime/SceneFrontlineSystems/SceneFrontlineSystems.h"


//外部
#include "../../../../GameObject/GameObjectRuntime/GameObjFrontSystems/GameObjFrontlineSystems.h"


SceneRuntimeInterface::SceneRuntimeInterface
(
	CameraContext::FrontlineSystems& cameraSystems_,
	GameObjectContext::FrontlineSystems& gameObjSystems_,
	SceneContext::FrontlineSystems& sceneSystems_
)
{
	std::get<std::unique_ptr<SceneRuntimeInterface::GameObject>>(systems) = 
		std::make_unique<GameObject>(gameObjSystems_);
	Logger::Log("Instantiate: GameObjectRuntimeInterface", "SceneRuntimeInterface.cpp");

	std::get<std::unique_ptr<SceneRuntimeInterface::Camera>>(systems) =
		std::make_unique<SceneRuntimeInterface::Camera>(cameraSystems_);
	Logger::Log("Instantiate: CameraRuntimeInterface", "SceneRuntimeInterface.cpp");

	std::get<std::unique_ptr<SceneRuntimeInterface::Scene>>(systems) =
		std::make_unique<SceneRuntimeInterface::Scene>(sceneSystems_);
	Logger::Log("Instantiate: SceneRuntimeInterface", "SceneRuntimeInterface.cpp");

}

SceneRuntimeInterface::Scene::Scene(SceneContext::FrontlineSystems& sceneSystems_)
	:sceneFrontlineSystems(sceneSystems_)
{

}

SceneRuntimeInterface::GameObject::GameObject(GameObjectContext::FrontlineSystems& gameObjSystems_)
	:gameObjSystems(gameObjSystems_)
{

}

SceneRuntimeInterface::Camera::Camera(CameraContext::FrontlineSystems& cameraSystems_)
	:cameraSystems(cameraSystems_)
{

}

void SceneRuntimeInterface::Scene::ChangeScene(std::string const& sceneName_)
{
	sceneFrontlineSystems.ChangeScene(sceneName_);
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

