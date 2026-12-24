#pragma once
#include "SceneSystems.h"
#include "AllSceneInterfaceFwd.h"
#include "../SceneContext.h"

//外部
#include "../../GameObject/Runtime/FrontSystems/GameObjFrontlineSystems.h"

#include "../../../LowerLayer/Resource/Camera/Runtime/CameraFrontlineSystems.h"


class SceneBehavior
{
	//おおざっぱだが必要な情報のみ開示したいのでフレンド登録
	friend class SceneContext;

	//シーンのコンフィグ
	struct SceneConfig;

public:

	//このシーンで使用しているカメラ、モデル、ライトなどの情報
	struct Output;

	//そこいらでインスタンス化させないため
	struct InstancingLicense;

	SceneBehavior(InstancingLicense license_);
	virtual ~SceneBehavior();

		
protected:

	//ゲームオブジェクトを作成し、そのアドレスを返す
	template<typename ObjType>
	ObjType* CreateObj(std::string const& name_)
	{
		return GetSystem<GameObjectContext::FrontlineSystems>()->CreateObj<ObjType>(name_);
	}

	//カメラの作成＆登録。同じくアドレスを返す
	template<StructuredBufferCameraData::SocketTag dstSocket, typename CameraType>
	CameraType* CreateCamera
	(
		std::string const& name_,
		std::optional<CameraDesc> const& cameraDesc_ = std::nullopt
	)
	{
		return GetSystem<CameraContext::FrontlineSystems>()->CreateCamera<dstSocket, CameraType>(cameraDesc_, name_);
	}

private:

	//ここの中でゲームオブジェクトの生成などの処理を書く。シーンが切り替わっても一発しか呼びません。
	virtual void Init() = 0;

	//SceneContext::SceneControllerのみ呼べる
	void Update(DebugContextDiplomat& debugContextDiplomat_);

	//シーンの切り替え、デバッグUIによるリセットボタンを押されたときに通る
	//ゲームオブジェクトのリセット、カメラのリセットメソッドを呼ぶ
	void Reset();

	//シーンのInit()の後に一括で一度だけ呼ばれる
	void SeparateModels();

	//シーンクリエイターがインスタンス化後に呼び出す
	void SetSystems(std::string const& sceneName_, SceneSystems sceneSystems_);

	//ゲームオブジェクトの初期化。その後、ゲームオブジェクトのInitInterfaceを削除する
	void InitAllGameObj(std::string const& sceneName_);

	//シーンクリエイターがプリセットカメラを備え付ける
	void CreatePresetCamera();

	//jsonファイルから設定を読み込み書き込まれたデータを取り込む
	void SetSceneConfig(std::unique_ptr<SceneConfig>&& sceneConfig_);

	//SceneControllerにこのシーンで使われているリソース伝えるため
	Output const& WatchSceneOutput()const;

	//ゲームオブジェクトの初期化専用インターフェースを削除する
	void DeleteInitInterface();

	//全トランスフォームのフレームフラグをリセットする
	void ResetAllTransformFrameFlags();

	//ゲームオブジェクト以外のトランスフォームの更新をする
	void UpdateTransform();

	template<typename T>
	auto* GetSystem()
	{
		return std::get<T*>(sceneSystems);
	}

	std::string const& WatchSceneName()const;

	//他コンテキストのシステム群
	SceneSystems sceneSystems;

	//シーンの出力物
	std::unique_ptr<Output> output;
	//シーンの設定
	std::unique_ptr<SceneConfig> sceneConfig;
	//あっちこっちでシーン名が必要になったので仕方なく
	std::string name;

	//シーンのインターフェース群
	SceneInterfacesUnique interfaces;
};


struct SceneBehavior::InstancingLicense
{

private:
	friend class SceneContext::SceneCreator;
	explicit InstancingLicense() = default;
};
