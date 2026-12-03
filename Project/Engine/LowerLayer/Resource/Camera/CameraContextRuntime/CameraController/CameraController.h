#pragma once
#include "../CameraFrontlineSystems.h"


class CameraContext::FrontlineSystems::CameraController
{
	class CameraDebugger;

public:

	CameraController(NexusFieldProof proof_);

	//主に、カメラソケットに接続されているカメラの更新処理を呼ぶ。
	//カメラソケットに接続されているカメラ群を返す
	std::unordered_map<CameraSocket::SocketTag, CameraBehavior*>* Update(CameraLibrary& cameraLibrary_);

	//ソケットに接続するカメラを接続する
	template<CameraSocket::SocketTag dstSocket_>
	void Connect(CameraBehavior* dstCamera_)
	{
		socketMap[dstSocket_] = dstCamera_;
	}


private:

	//ソケットに接続されているカメラ(描画のために使用しているカメラ)の更新処理を呼ぶ
	std::unordered_map<CameraSocket::SocketTag, CameraBehavior*>* RunAllCamera();

	//カメラのデバッグを行う
	void DebugCamera
	(
		std::unordered_map<CameraSocket::SocketTag, CameraBehavior*>& curCameras_,
		CameraLibrary& cameraLibrary_
	);


	//現在のカメラソケットに接続しているカメラ
	std::unordered_map<CameraSocket::SocketTag, CameraBehavior*> socketMap;

};

