#include "SceneRuntimeInterface.h"
#include "../../../Runtime/FrontlineSystems/SceneFrontlineSystems.h"


//外部
#include "../../../../GameObject/Runtime/FrontSystems/GameObjFrontlineSystems.h"

#include "../../../../../LowerLayer/Platform/InputContext/Runtime/FrontlineSystems/InputFrontlineSystems.h"

#include "../../../../../LowerLayer/Platform/FrameContext/Runtime/FrontlineSystems/FrontlineSystems.h"

namespace
{
	auto const fileName = "SceneRuntimeInterface.cpp";
}

SceneRuntimeInterface::SceneRuntimeInterface
(
	CameraContext::FrontlineSystems& cameraSystems_,
	GameObjectContext::FrontlineSystems& gameObjSystems_,
	SceneContext::FrontlineSystems& sceneSystems_,
	InputContext::FrontlineSystems& inputSystems_,
	FrameContext::FrontlineSystems& frameSystems_
)
{
	std::get<std::unique_ptr<SceneRuntimeInterface::GameObject>>(systems) = 
		std::make_unique<GameObject>(gameObjSystems_);
	Logger::Log("Instantiate: GameObjectRuntimeInterface", fileName);

	std::get<std::unique_ptr<SceneRuntimeInterface::Camera>>(systems) =
		std::make_unique<SceneRuntimeInterface::Camera>(cameraSystems_);
	Logger::Log("Instantiate: CameraRuntimeInterface", fileName);

	std::get<std::unique_ptr<SceneRuntimeInterface::Scene>>(systems) =
		std::make_unique<SceneRuntimeInterface::Scene>(sceneSystems_);
	Logger::Log("Instantiate: SceneRuntimeInterface", fileName);

	std::get<std::unique_ptr<SceneRuntimeInterface::Input>>(systems) =
		std::make_unique<SceneRuntimeInterface::Input>(inputSystems_);
	Logger::Log("Instantiate: InputRuntimeInterface", fileName);

	std::get<std::unique_ptr<SceneRuntimeInterface::Frame>>(systems) =
		std::make_unique<SceneRuntimeInterface::Frame>(frameSystems_);
	Logger::Log("Instantiate: FrameRuntimeInterface", fileName);

}

SceneRuntimeInterface::Frame::Frame(FrameContext::FrontlineSystems& frameSystems_)
	:frameSystems(frameSystems_)
{

}


SceneRuntimeInterface::Input::Input(InputContext::FrontlineSystems& inputSystems_)
	:inputSystems(inputSystems_)
{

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


void SceneRuntimeInterface::Frame::SetTimeScale(float scale_)
{
	frameSystems.SetTimeScale(scale_);
}

void SceneRuntimeInterface::Frame::SetTimeScaleForDuration(float scale_, float seconds_)
{
	frameSystems.SetTimeScaleForDuration(scale_, seconds_);
}

float SceneRuntimeInterface::Frame::WatchTimeScale()const
{
	return frameSystems.WatchTimeScale();
}

float SceneRuntimeInterface::Frame::WatchScaledDeltaTime()const
{
	return frameSystems.WatchScaledDeltaTime();
}

float SceneRuntimeInterface::Frame::WatchDeltaTime()const
{
	return frameSystems.WatchDeltaTime();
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


bool SceneRuntimeInterface::Input::HasActionActivated(std::string const& action_, UINT padIndex_)const
{
	return inputSystems.HasActionActivated(action_, padIndex_);
}

template<InputTag::Dir dir>
Vector2 SceneRuntimeInterface::Input::PadStick(UINT padIndex_)const
{
	return inputSystems.PadStick<dir>(padIndex_);
}

template<InputTag::Dir dir>
float SceneRuntimeInterface::Input::PadTrigger(UINT padIndex_)const
{
	return inputSystems.PadTrigger<dir>(padIndex_);
}


template
Vector2 SceneRuntimeInterface::Input::PadStick<InputTag::Dir::kLeft>(UINT padIndex_)const;
template
Vector2 SceneRuntimeInterface::Input::PadStick<InputTag::Dir::kRight>(UINT padIndex_)const;


template
float SceneRuntimeInterface::Input::PadTrigger<InputTag::Dir::kLeft>(UINT padIndex_)const;
template
float SceneRuntimeInterface::Input::PadTrigger<InputTag::Dir::kRight>(UINT padIndex_)const;

