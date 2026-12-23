#pragma once
#include "../../../SceneContext.h"


//外部
#include "../../../../../LowerLayer/Resource/Camera/Runtime/CameraFrontlineSystems.h"

#include "../../../../GameObject/GameObjectContext.h"

#include "../../../../../LowerLayer/Platform/Input/InputContext.h"
#include "../../../../../LowerLayer/Platform/Input/Runtime/InputInterface/GamePad/PadButton.h"

#include "../../../../../LowerLayer/Platform/Frame/FrameContext.h"

#include "../../../../../LowerLayer/Platform/Audio/AudioContext.h"

#include "../../../../../Math/Vector/Vector2.h"


class GameObjectBehavior;

class SceneRuntimeInterface
{
public:

	//触りやすいようにタグを定義
	enum class SystemTag
	{
		kGameObject,
		kCamera,
		kScene,
		kInput,
		kFrame,
		kAudio,
		kFileIO
	};

	SceneRuntimeInterface
	(
		CameraContext::FrontlineSystems& cameraSystems_,
		GameObjectContext::FrontlineSystems& gameObjSystems_,
		SceneContext::FrontlineSystems& sceneSystems_,
		InputContext::FrontlineSystems& inputSystems_,
		FrameContext::FrontlineSystems& frameSystems_,
		AudioContext::FrontlineSystems& audioSystems_
	);

	template<SystemTag tag>
	auto& RefSystem()
	{
		return *std::get<std::unique_ptr<typename TagTraits<tag>::ClassType>>(systems);
	}

private:

	class FileIO
	{
	public:

		FileIO(SceneContext::FrontlineSystems& sceneSystems_);

		//読み込む対象のジェーソンファイルのサブフォルダとファイル名を引数へ
		//戻り値をOpenReadNode()とかに入れてください
		std::string GetJsonFileName(std::vector<std::string> const& subFolders_, std::string const& fileName_)const;
		//対象のジェーソンファイルからnest_分掘ったノードを返します。
		ReadNode OpenReadNode(std::string const& jsonFileName_, std::vector<std::string> const& nest_ = {})const;
		WriteNode OpenWriteNode(std::string const& jsonFileName_, std::vector<std::string> const& nest_ = {})const;
		void Save(std::string const& jsonFileName_)const;

	private:

		SceneContext::FrontlineSystems& sceneSystems;
	};

	class Audio
	{
	public:

		Audio(AudioContext::FrontlineSystems& audioSystems_);

		//効果音を再生する。止めたり音量を変えたりするためのIDを返す。volume_は0.0～1.0
		PlaybackId PlaySE(std::string const& soundName_, float volume_ = 0.5f);
		//停止中の効果音をIDを指定してもう一度再生する。ほぼ使わん
		void PlaySE(PlaybackId id_);
		//効果音を止める。ほぼ使わん
		void StopSE(PlaybackId id_);
		//効果音の音量を変える
		void ChangeVolumeSE(PlaybackId id_, float volume_);
		//BGMを最初から再生する。すでに鳴っているBGMは置き換わる
		void PlayBGM(std::string const& soundName_, bool isLoop_ = false, float volume_ = 0.5f);
		//止めているBGMを途中から再開する
		void PlayBGM();
		//BGMを止める
		void StopBGM();
		//BGMの音量を変える
		void ChangeVolumeBGM(float volume_);

	private:

		AudioContext::FrontlineSystems& audioSystems;
	};

	class Frame
	{
	public:

		Frame(FrameContext::FrontlineSystems& frameSystems_);

		//タイムスケールを設定する(1.0で通常、0.5で半分の速さ)。0以上で
		void SetTimeScale(float scale_);
		//一定時間(実時間)だけタイムスケールを切り替える。ヒットストップやスローの演出用
		void SetTimeScaleForDuration(float scale_, float seconds_);
		//現在有効なタイムスケールを返す
		float WatchTimeScale()const;
		//スケーリングされたデルタタイムを返す。基本はこっち
		float WatchScaledDeltaTime()const;
		//スケーリングされていないデルタタイムを返す。スローやストップの影響を受けたくなければこれを
		float WatchDeltaTime()const;

	private:

		FrameContext::FrontlineSystems& frameSystems;
	};

	class Input
	{
	public:

		Input(InputContext::FrontlineSystems& inputSystems_);

		//アクションでマッピングされた入力の検知結果を返す
		bool HasActionActivated(std::string const& action_, UINT padIndex_ = 0)const;
		//パッドスティックの倒し込み具合を返す
		template<InputTag::Dir dir>
		Vector2 PadStick(UINT padIndex_ = 0)const;
		//パッドトリガーボタンの押し込みを返す
		template<InputTag::Dir dir>
		float PadTrigger(UINT padIndex_ = 0)const;

	private:

		InputContext::FrontlineSystems& inputSystems;

	};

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
		//カメラを検索
		CameraBehavior* FindCamera(std::string const& name_)
		{
			return cameraSystems.PullCamera(name_);
		}
		//ソケットに接続されているカメラにアクセス(nullの可能性あり)
		template<StructuredBufferCameraData::SocketTag dstSocket>
		CameraBehavior* AccessCamera()
		{
			return cameraSystems.AccessCamera<dstSocket>();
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
		std::unique_ptr<Scene>,
		std::unique_ptr<Input>,
		std::unique_ptr<Frame>,
		std::unique_ptr<Audio>,
		std::unique_ptr<FileIO>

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

template<>
struct SceneRuntimeInterface::TagTraits<SceneRuntimeInterface::SystemTag::kInput>
{
	using ClassType = Input;
};

template<>
struct SceneRuntimeInterface::TagTraits<SceneRuntimeInterface::SystemTag::kFrame>
{
	using ClassType = Frame;
};

template<>
struct SceneRuntimeInterface::TagTraits<SceneRuntimeInterface::SystemTag::kAudio>
{
	using ClassType = Audio;
};

template<>
struct SceneRuntimeInterface::TagTraits<SceneRuntimeInterface::SystemTag::kFileIO>
{
	using ClassType = FileIO;
};
