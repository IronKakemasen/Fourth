#pragma once
#include "../CameraFrontlineSystems.h"


class CameraContext::FrontlineSystems::CameraController
{
	class CameraDebugger;

public:

	CameraController(NexusFieldProof proof_);
	~CameraController();


	//主に、カメラソケットに接続されているカメラの更新処理を呼ぶ。
	//カメラソケットに接続されているカメラ群を返す
	std::unordered_map<StructuredBufferCameraData::SocketTag, CameraBehavior*>* RunSockedCamera
	(
		CameraLibrary& cameraLibrary_,
		SceneRuntimeInterface& runtimeInterface_,
		SceneDebugInterface& debugInterface_,
		DebugContextDiplomat& debugContextDiplomat_
	);

	//全てのカメラのリセットを呼ぶ
	//シーン切り替えの時に
	void ResetAllCamera
	(
		CameraLibrary& cameraLibrary_,
		SceneRuntimeInterface& runtimeInterface_
	);


	//ソケットに接続するカメラを接続する
	template<StructuredBufferCameraData::SocketTag dstSocket>
	void Connect(CameraBehavior* dstCamera_)
	{
		socketedCameraMap[dstSocket] = dstCamera_;
	}

	//ソケットに接続されているカメラを返す(nullの可能性あり)
	template<StructuredBufferCameraData::SocketTag dstSocket>
	CameraBehavior* AccessCamera()
	{
		auto it = socketedCameraMap.find(dstSocket);
		if (it != socketedCameraMap.end())
		{
			return (*it).second;
		}

		return nullptr;
	}

private:

	//ソケットに接続されているカメラ(描画のために使用しているカメラ)の更新処理を呼ぶ
	std::unordered_map<StructuredBufferCameraData::SocketTag, CameraBehavior*>* RunAllCamera
	(
		SceneRuntimeInterface& runtimeInterface_
	);

	//現在のカメラソケットに接続しているカメラ群
	std::unordered_map<StructuredBufferCameraData::SocketTag, CameraBehavior*> socketedCameraMap;
	//カメラのデバッガー
	std::unique_ptr<CameraDebugger> cameraDebugger;

};

	