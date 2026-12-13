#pragma once
#include "../GameObjFrontlineSystems.h"


//外部
#include "../../../../Scene/SceneStructure/AllSceneInterfaceFwd.h"


class GameObjectContext::FrontlineSystems::GameObjController
{
	//ジェーソンファイルからオブジェの情報を引っ張ってくる
	class ObjDataLoader;
	//ゲームオブジェクトのパラメーター表示、変更、保存をImGuiでおこなう
	class ObjDebugger;

public:

	GameObjController(NexusFieldProof proof_);
	~GameObjController();

	//シーンが作成された後に、
	//ゲームオブジェクトの、Awake()とStart()を呼ぶ
	void InitAllGameObj
	(
		std::string const& sceneName_,
		ObjLibrary& objLibrary_,
		SceneInterfacesPtr sceneInterfacesPtr_
	);

	void Update
	(
		ObjLibrary& objLibrary_,
		SceneRuntimeInterface& runtimeInterface_,
		SceneDebugInterface& debugInterface_,
		DebugContextDiplomat& debugContextDiplomat_
	);

	//全てのゲームオブジェクトのリセットを呼ぶ
	void Reset
	(
		ObjLibrary& objLibrary_,
		SceneRuntimeInterface& runtimeInterface_
	);

	//ゲームオブジェクトのトランスフォームの更新フラグをリセットする
	//一律で同じ場所でトランスフォームのリセット呼びたいので別の場所で呼び出す
	void ResetObjTransformFrameFlag(ObjLibrary& objLibrary_);

private:

	//ゲームオブジェクトの更新処理を呼ぶ
	void RunAllGameObj
	(
		ObjLibrary& objLibrary_,
		SceneRuntimeInterface& runtimeInterface_,
		DebugContextDiplomat& debugContextDiplomat_
	);

	std::unique_ptr<ObjDebugger> objDebugger;
};

