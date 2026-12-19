#pragma once
#include "../CameraCreator/CameraCreator.h"
#include "../../../../../Assets/Shared/StructuredBufferCameraData.h"


class DebugContextDiplomat;

class CameraContext::FrontlineSystems
{
	//そのシーンに存在するカメラのライブラリ
	class CameraLibrary;
	//カメラのアップデートを読んだり、デバッグ操作などを行う
	class CameraController;

public:


	FrontlineSystems(NexusFieldProof proof_, CameraCreator& cameraCreator_);
	~FrontlineSystems();

	//カメラの作成
	template<StructuredBufferCameraData::SocketTag dstSocket,typename CameraType>
	CameraType* CreateCamera
	(
		std::optional<CameraDesc> const& cameraDesc_,
		std::string const& name_
	)
	{
		static_assert
		(
			dstSocket != StructuredBufferCameraData::SocketTag::kCount,
			"do not select kCount at CreateCamera()"
		);

		//カメラの実体作成
		std::unique_ptr<CameraType> cameraUnique = cameraCreator.Create<CameraType>();
		CameraType* cameraPtr = cameraUnique.get();

		//実質カメラのコンストラクタ的初期化関数を呼ぶ
		static_cast<CameraBehavior*>(cameraPtr)->Init(cameraDesc_);

		//カメラライブラリーにぶっこんで、
		ImportCamera(std::move(cameraUnique), name_);

		//カメラソケットに接続する(kNoneなら接続しない)
		if constexpr (dstSocket != StructuredBufferCameraData::SocketTag::kNone) Connect<dstSocket>(name_);
		

		return cameraPtr;
	}

	//カメラを目的のソケットへ接続する
	template<StructuredBufferCameraData::SocketTag dstSocket>
	void ConnectCameraToSocket(std::string const& cameraName_)
	{
		static_assert
		(
			dstSocket != StructuredBufferCameraData::SocketTag::kCount,
			"do not select kCount at ConnectCameraToSocket()"
		);

		Connect<dstSocket>(cameraName_);
	}

	//カメラのアップデート
	//socketMapにあるカメラのアップデートを呼ぶ。バッチングは別機関で行う
	std::unordered_map<StructuredBufferCameraData::SocketTag, CameraBehavior*>* UpdateCameraController
	(
		SceneRuntimeInterface& runtimeInterface_,
		SceneDebugInterface& debugInterface_,
		DebugContextDiplomat& debugContextDiplomat_
	);

	//全てのカメラのリセットを呼ぶ
	void ResetAllCamera(SceneRuntimeInterface& runtimeInterface_);

	//カメラの検索
	CameraBehavior* FindCamera(std::string const& name_);
	//ソケットに接続されているカメラをかえす
	template<StructuredBufferCameraData::SocketTag dstSocket>
	CameraBehavior* AccessCamera();

private:

	void ImportCamera(std::unique_ptr<CameraBehavior>&& camera_, std::string const& name_);
	CameraBehavior* PullCamera(std::string const& name_);

	//明示的実体化必要
	template<StructuredBufferCameraData::SocketTag to>
	void Connect(std::string const& name_);
	//これも
	template<StructuredBufferCameraData::SocketTag to>
	CameraBehavior* AccessSocketedCamera();

	std::unique_ptr<CameraLibrary> cameraLibrary;
	std::unique_ptr<CameraController> cameraController;
	CameraCreator& cameraCreator;

};

