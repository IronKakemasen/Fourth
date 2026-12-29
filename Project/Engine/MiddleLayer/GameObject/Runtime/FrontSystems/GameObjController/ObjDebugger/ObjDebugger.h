#pragma once
#include "../GameObjController.h"

class GameObjectContext::FrontlineSystems::GameObjController::ObjDebugger
{
public:

	ObjDebugger(NexusFieldProof proof_);

	//フォーカスされたゲームオブジェクトの情報をインスペクターウィンドウに描画する
	void ShowObjectInfoInInspector
	(
		DebugContextDiplomat& debugContextDiplomat_,
		ObjLibrary& objLibrary_,
		SceneDebugInterface& debugInterface_
	);

private:

	//フォーカスされたオブジェクト検索
	bool FindFocusedObjName(std::string const& dst_, ObjLibrary& objLibrary_);
	//インデックスからオブジェクトのポインタを取得
	GameObjectBehavior* AccessObj(ObjLibrary& objLibrary_);


	//ゲームオブジェクト共通のパラメーターのデバッグ
	void CommonDebug(GameObjectBehavior* obj_);
	//ゲームオブジェクトのDebug()を呼ぶ
	void CallObjDebugFunc(GameObjectBehavior* obj_, SceneDebugInterface& debugInterface_);

	//ゲームオブジェクトにアタッチできるシステムごとにデバッグする
	template<typename SystemType>
	void DebugAttachableSystem(GameObjectBehavior* obj_);

	//オブジェ検索の効率化を図るため検索したオブジェクトのインデックスと名前は保存
	std::pair<UINT,std::string> dstObjIndex_name;
	
};

template<>
void GameObjectContext::FrontlineSystems::GameObjController::ObjDebugger::DebugAttachableSystem<Transform>(GameObjectBehavior* obj_);
template<>
void GameObjectContext::FrontlineSystems::GameObjController::ObjDebugger::DebugAttachableSystem<ModelManipulator>(GameObjectBehavior* obj_);
template<>
void GameObjectContext::FrontlineSystems::GameObjController::ObjDebugger::DebugAttachableSystem<LightManipulator>(GameObjectBehavior* obj_);

