#pragma once
#include "../CameraBehavior.h"
#include "../../../../../Math/Vector/Vector3.h"
#include "../../../../../Math/Quaternion/Quaternion.h"

class Transform;

struct CameraBehavior::CameraTransform
{
private:

	friend class CameraBehavior;

	//投影方法関連
	struct Projection
	{
		float farClip = 1000.0f;
		float nearClip = 0.1f;
		float fovY = ProjectConfig::Window::kDefaultFovY;
		float aspectRatio =  (float)ProjectConfig::Window::Width() / (float)ProjectConfig::Window::Height();
	};

	//カメラ専用のトランスフォームパラメータ
	struct Base
	{
		Vector3 pos;
		//ワールド空間での視線方向
		Vector3 lookDir;
		Vector3 rotation;
		Quaternion quaternion;
		float rotationInterpolationCoe = 0.1f;
		//ポジションのみを追跡したい場合
		Transform const* followTarget = nullptr;
		Transform* parent = nullptr;
	};

	//行列群
	struct Matrices
	{
		Matrix4x4 world;
		Matrix4x4 view;
		Matrix4x4 proj;
		Matrix4x4 viewProj;
	};

public:

	CameraTransform(InstantiateLicence licence_);

	void Clear();
	//ペアレント化
	void BeChild(Transform* parent_);
	//フォロー。追跡対象を追加するだけで、どう活用するかは使い手次第
	void Follow(Transform const* followTarget_);
	//追跡対象のトランスフォームのワールド座標を見る
	Vector3 WatchFollowTargetWorldPos()const;


	//パラメータ変動
	void TranslatePosition(const Vector3& dstPos_);
	void LookAt(const Vector3& dstDirection_);
	void ChangeRotation(Vector3 const& dstRotation_);
	void RotationInterpolationCoe(float dst_);
	void FovY(float dst_);

	Vector3 const& WatchLookDir()const;
	Vector3 const& WatchPos()const;
	Vector3 const& WatchRotation()const;
	Vector3 CalcForward()const;

private:

	Base base;
	Projection projection;
	Matrices matrices;

	//初期値でクリアするために所持できるようにする
	std::unique_ptr<CameraDesc> cameraDesc;

	//回転更新処理
	void RotationUpdate();
	//透視投影作成(リバースZ対応)
	void UpdateProjectionMatrixReverseZ();

	//描画用の行列更新
	void UpdateMatrices();

	//バッチング処理で使用
	auto const& WatchMatrices()const { return matrices; }
	auto const& WatchBase()const { return base; }
	auto const WatchWorldPosition()const
	{
		return Vector3
		{
			matrices.world.data.m[3][0],
			matrices.world.data.m[3][1],
			matrices.world.data.m[3][2]
		};
	}

	//コンストラクタの代わり
	void SetDesc(std::optional<CameraDesc> const& desc_);

	//パラメーターのデバッグ表示
	void Debug();

};

