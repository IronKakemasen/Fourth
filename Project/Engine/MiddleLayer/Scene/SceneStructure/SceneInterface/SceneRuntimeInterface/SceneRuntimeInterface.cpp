#include "SceneRuntimeInterface.h"
#include "../../../Runtime/FrontlineSystems/SceneFrontlineSystems.h"


//外部
#include "../../../../GameObject/Runtime/FrontSystems/GameObjFrontlineSystems.h"

#include "../../../../../LowerLayer/Platform/Input/Runtime/FrontlineSystems/InputFrontlineSystems.h"

#include "../../../../../LowerLayer/Platform/Frame/Runtime/FrontlineSystems/FrameFrontlineSystems.h"

#include "../../../../../LowerLayer/Platform/Audio/Runtime/FrontlineSystems/AudioFrontlineSystems.h"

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
	FrameContext::FrontlineSystems& frameSystems_,
	AudioContext::FrontlineSystems& audioSystems_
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

	std::get<std::unique_ptr<SceneRuntimeInterface::Audio>>(systems) =
		std::make_unique<SceneRuntimeInterface::Audio>(audioSystems_);
	Logger::Log("Instantiate: AudioRuntimeInterface", fileName);

	std::get<std::unique_ptr<SceneRuntimeInterface::FileIO>>(systems) =
		std::make_unique<SceneRuntimeInterface::FileIO>(sceneSystems_);
	Logger::Log("Instantiate: FileIORuntimeInterface", fileName);

}

SceneRuntimeInterface::Audio::Audio(AudioContext::FrontlineSystems& audioSystems_)
	:audioSystems(audioSystems_)
{

}

SceneRuntimeInterface::FileIO::FileIO(SceneContext::FrontlineSystems& sceneSystems_)
	:sceneSystems(sceneSystems_)
{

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

[[nodiscard]] std::string SceneRuntimeInterface::FileIO::GetJsonFileName
(
	std::vector<std::string> const& subFolders_, 
	std::string const& fileName_
)const
{
	return sceneSystems.GetJsonFileName(subFolders_, fileName_);
}

[[nodiscard]] ReadNode SceneRuntimeInterface::FileIO::OpenReadNode
(
	std::string const& jsonFileName_,
	std::vector<std::string> const& nest_
)const
{
	return sceneSystems.OpenReadNode(jsonFileName_, nest_);
}

[[nodiscard]] WriteNode SceneRuntimeInterface::FileIO::OpenWriteNode
(
	std::string const& jsonFileName_, 
	std::vector<std::string> const& nest_
)const
{
	return sceneSystems.OpenWriteNode(jsonFileName_, nest_);
}

void SceneRuntimeInterface::FileIO::Save(std::string const& jsonFileName_)const
{
	sceneSystems.Save(jsonFileName_);
}

PlaybackId SceneRuntimeInterface::Audio::PlaySE(std::string const& soundName_, float volume_)
{
	return audioSystems.PlaySE(soundName_, volume_);
}

void SceneRuntimeInterface::Audio::PlaySE(PlaybackId id_)
{
	audioSystems.PlaySE(id_);
}

void SceneRuntimeInterface::Audio::StopSE(PlaybackId id_)
{
	audioSystems.StopSE(id_);
}

void SceneRuntimeInterface::Audio::ChangeVolumeSE(PlaybackId id_, float volume_)
{
	audioSystems.ChangeVolumeSE(id_, volume_);
}

void SceneRuntimeInterface::Audio::PlayBGM(std::string const& soundName_, bool isLoop_, float volume_)
{
	audioSystems.PlayBGM(soundName_, isLoop_, volume_);
}

void SceneRuntimeInterface::Audio::PlayBGM()
{
	audioSystems.PlayBGM();
}

void SceneRuntimeInterface::Audio::StopBGM()
{
	audioSystems.StopBGM();
}

void SceneRuntimeInterface::Audio::ChangeVolumeBGM(float volume_)
{
	audioSystems.ChangeVolumeBGM(volume_);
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

