#pragma once

//外部
#include "../../../../../Assets/Shared/StructuredBufferCameraData.h"

struct CameraDesc;
class Transform;
class SceneDebugInterface;
class SceneRuntimeInterface;


//インターフェースを汚したくないのでフレンド登録する
class CameraContext;


class CameraBehavior
{
	friend class CameraContext;
	
	//カメラ専用のトランスフォーム
	struct CameraTransform;


public:

	//生成できる者を制限する
	struct InstantiateLicence;

	CameraBehavior(InstantiateLicence licence_);
	virtual ~CameraBehavior();
	
	//クリア
	void Clear();
	//ペアレント化
	void BeChild(Transform* parent_);
	//フォロー
	void Follow(Transform* followTarget_);


protected:

	CameraTransform& RefTransform();

private:

	//カメラ専用のトランスフォーム
	std::unique_ptr<CameraTransform> trans;

	//お好きにどうぞな更新処理。一括で誰かが呼びます
	virtual void Update(SceneRuntimeInterface& sceneRuntimeInterface_) = 0;
	//継承先カメラの固有のデバッグ表記
	virtual void Debug(SceneDebugInterface& debugInterface_) = 0;
	//カメラのリセット。シーン切り替えの時などに呼ばれます
	virtual void Reset(SceneRuntimeInterface& sceneRuntimeInterface_) = 0;


	//一括で誰かが呼びます
	void UpdateMatrices();

	//カメラクラスを作成できる者を制限するための初期化関数
	void Init(std::optional<CameraDesc> const& desc_);

	//バッチング処理のため
	StructuredBufferCameraData::CameraDataCPUGPU OutCameraData()const;

	//カメラ専用のトランスフォームのデバッグ表示
	void DebugCameraTransform();

};


struct CameraBehavior::InstantiateLicence
{
private:
	friend class CameraContext;
	explicit InstantiateLicence() = default;
};
