#include "PreCompileHeader.h"
#include "CameraController.h"
#include "CameraDebugger/CameraDebugger.h"


CameraContext::FrontlineSystems::CameraController::CameraController(NexusFieldProof proof_)
{
	cameraDebugger = std::make_unique<CameraDebugger>(proof_);
	Logger::Log("Instantiate: CameraDebugger", "CameraController.cpp");

}

CameraContext::FrontlineSystems::CameraController::~CameraController()
{

}

std::unordered_map<CameraSocket::SocketTag, CameraBehavior*>* CameraContext::FrontlineSystems::CameraController::Update
(
	CameraLibrary& cameraLibrary_,
	DebugContextDiplomat& debugContextDiplomat_
)
{
	//ヒエラルキーウィンドウでフォーカスされたカメラの情報をインスペクターウィンドウで操作する
	cameraDebugger->Update(socketedCameraMap, cameraLibrary_, debugContextDiplomat_);

	//カメラの更新処理を呼び、接続中のカメラのポインタ群を返す
	return RunAllCamera();
}


std::unordered_map<CameraSocket::SocketTag, CameraBehavior*>* CameraContext::FrontlineSystems::CameraController::RunAllCamera()
{
	//更新する必要があるカメラ(描画のために使用しているカメラ)の更新処理を呼ぶ
	for (auto& [key, camera] : socketedCameraMap)
	{
		camera->Update();
		camera->UpdateMatrices();
	}

	return &socketedCameraMap;
}