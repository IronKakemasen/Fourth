#pragma once



//外部
#include "../../../../../LowerLayer/Resource/Camera/CameraContextRuntime/CameraFrontlineSystems.h"

#include "../../../../GameObject/GameObjectContext.h"

class GameObjectBehavior;

class SceneRuntimeInterface
{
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

public:

	SceneRuntimeInterface
	(
		CameraContext::FrontlineSystems& cameraSystems_,
		GameObjectContext::FrontlineSystems& gameObjSystems_
	);

	GameObject& RefSystemAboutGameObject();

	//カメラ切り替えコマンドを返す
	//ゲームオブジェクトが好きなタイミングでカメラを切り替えられるように
	template<CameraSocket::SocketTag dstSocket>
	[[nodiscard]] CameraContext::FrontlineSystems::CmdConnectCamera<dstSocket> GetCmdConnectCamera()
	{
		return cameraSystems.GetCmdConnectCamera<dstSocket>();
	}




private:

	CameraContext::FrontlineSystems& cameraSystems;

	std::unique_ptr<GameObject> gameObject;
};

