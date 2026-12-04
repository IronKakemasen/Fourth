#pragma once
#include "../CameraController.h"

class CameraContext::FrontlineSystems::CameraController::CameraDebugger
{
public:

	CameraDebugger(NexusFieldProof proof_);

	void Update
	(
		std::unordered_map<CameraSocket::SocketTag, CameraBehavior*>& cameraMap_,
		CameraLibrary& cameraLibrary_,
		DebugContextDiplomat& debugContextDiplomat_
	);

private:

	//フォーカスされたカメラの情報をインスペクターウィンドウに描画する
	void ShowCameraInfoInInspector
	(
		std::unordered_map<CameraSocket::SocketTag, CameraBehavior*>& socketedCameraMap_,
		CameraLibrary& cameraLibrary_,
		DebugContextDiplomat& debugContextDiplomat_
	);

	//ヒエラルキーウィンドウにカメラの名前を登録する
	//ゲームオブジェクトのときと違って、母数が少ないのでカメラの更新処理とは別にここで１ループします
	void AddCameraNameToHierarchyWindow
	(
		std::unordered_map<CameraSocket::SocketTag, CameraBehavior*>& socketedCameraMap_,
		CameraLibrary& cameraLibrary_,
		DebugContextDiplomat& debugContextDiplomat_
	);

	//カメラ共通のデバッグ表示
	//リターンで
	void CommonDebug
	(
		CameraBehavior* dstCamera_,
		std::unordered_map<CameraSocket::SocketTag, CameraBehavior*>& socketedCameraMap_
	);

	//カメラを検索する。無かったら止まるかヌルが返ります
	CameraBehavior* FindFocusedCamera(CameraLibrary& cameraLibrary_,std::string const& dstName_);

};

