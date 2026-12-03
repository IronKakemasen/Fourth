#pragma once
#include "../CameraController.h"

class CameraContext::FrontlineSystems::CameraController::CameraDebugger
{
public:

	CameraDebugger(NexusFieldProof proof_);

	//フォーカスされたカメラの情報をインスペクターウィンドウに描画する
	void ShowCameraInfoInInspector
	(
		DebugContextDiplomat& debugContextDiplomat_,
		std::unordered_map<CameraSocket::SocketTag, CameraBehavior*>& cameraMap_
	);


private:

};

