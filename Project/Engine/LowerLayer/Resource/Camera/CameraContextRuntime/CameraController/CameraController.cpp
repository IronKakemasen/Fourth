#include "PreCompileHeader.h"
#include "CameraController.h"
#include "../../CameraStructure/CameraBehavior.h"



CameraContext::FrontlineSystems::CameraController::CameraController(NexusFieldProof proof_)
{

}

std::unordered_map<CameraSocket::SocketTag, CameraBehavior*>* CameraContext::FrontlineSystems::CameraController::Update
(
	CameraLibrary& cameraLibrary_
)
{
	return RunAllCamera();
}

void CameraContext::FrontlineSystems::CameraController::DebugCamera
(
	std::unordered_map<CameraSocket::SocketTag, CameraBehavior*>& curCameras_,
	CameraLibrary& cameraLibrary_
)
{

}


std::unordered_map<CameraSocket::SocketTag, CameraBehavior*>* CameraContext::FrontlineSystems::CameraController::RunAllCamera()
{

	//更新する必要があるカメラ(描画のために使用しているカメラ)の更新処理を呼ぶ
	for (auto& [key, camera] : socketMap)
	{
		camera->Update();
		camera->UpdateMatrices();
	}

	return &socketMap;
}