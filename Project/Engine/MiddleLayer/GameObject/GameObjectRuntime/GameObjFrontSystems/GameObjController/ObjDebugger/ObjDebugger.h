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
		ObjLibrary& objLibrary_
	);

private:


};

