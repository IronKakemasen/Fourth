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

std::unordered_map<StructuredBufferCameraData::SocketTag, CameraBehavior*>* CameraContext::FrontlineSystems::CameraController::Update
(
	CameraLibrary& cameraLibrary_,
	SceneRuntimeInterface& runtimeInterface_,
	SceneDebugInterface& debugInterface_,
	DebugContextDiplomat& debugContextDiplomat_
)
{
	//ヒエラルキーウィンドウでフォーカスされたカメラの情報をインスペクターウィンドウで操作する
	cameraDebugger->Update(socketedCameraMap, cameraLibrary_, debugInterface_,debugContextDiplomat_);

	//カメラの更新処理を呼び、接続中のカメラのポインタ群を返す
	return RunAllCamera(runtimeInterface_);
}


std::unordered_map<StructuredBufferCameraData::SocketTag, CameraBehavior*>* CameraContext::FrontlineSystems::CameraController::RunAllCamera
(
	SceneRuntimeInterface& runtimeInterface_
)
{
	//更新する必要があるカメラ(描画のために使用しているカメラ)の更新処理を呼ぶ
	for (auto& [key, camera] : socketedCameraMap)
	{
		camera->Update(runtimeInterface_);
		camera->UpdateMatrices();
	}

	return &socketedCameraMap;
}