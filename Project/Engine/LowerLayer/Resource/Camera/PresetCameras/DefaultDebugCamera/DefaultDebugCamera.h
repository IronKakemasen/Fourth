#pragma once
#include "../../CameraStructure/CameraBehavior.h"

class DefaultDebugCamera :public CameraBehavior
{
public:

	DefaultDebugCamera(InstantiateLicence licence_) :CameraBehavior(licence_) {}

	//お好きなように更新処理をどうぞ
	virtual void Update(SceneRuntimeInterface& runtimeInterface_)override;
	//ここで書いたデバッグUIはインスペクターウィンドウで表示される
	virtual void Debug(SceneDebugInterface& debugInterface_)override;
};

