#pragma once
#include "../Quaternion/Quaternion.h"

//トランスフォームを統括するものたち
class ModelContext;
class GameObjectContext;

class Transform
{
	static inline const Vector3 kRight	 = { 1.0f,0.0f,0.0f };
	static inline const Vector3 kUp		 = { 0.0f,1.0f,0.0f };
	static inline const Vector3 kBeyond  = { 0.0f,0.0f,1.0f };

	Vector3 pos;						//ワールド座標またはローカル座標
	Vector3 scale;						//スケール
	Vector3 lookDir;					//ワールド空間での向いている方向
	Vector3 rotation;					//ワールド空間の向いている方向に対する追加回転用のヨーピッチロール
	Quaternion quaternion;				//回転用クォータニオン
	float rotationInterpolationCoe{};	//回転補完係数
	Matrix4x4 worldMatrix;				//キャッシュ用ワールド行列
	std::vector<Transform*> children;	//子孫
	Transform* parent = nullptr;		//親
	bool hasTransformChanged{};			//ワールド行列をアップデートするかどうかに関わる
	bool needRotationUpdate{};			//回転補完がまだなのかどうか
	bool updatedThisFrame{};			//1フレーム１きり更新ガード
	UINT needOverrideBufferCnt = (UINT)ProjectConfig::Render::NumBuffer::kDoubleBuffer;		//バッファへのバッチング処理時に使用

public:

	Transform()
	{
		Clear();
	}

	~Transform()
	{
		//親がいれば、先に親の子リストから自分を外す
		if (parent) parent->BreakRelationship(this);
		
		//子がいれば、全員の親ポインタを外す
		for (auto* child : children)
		{
			if (child) child->parent = nullptr;
		}
	}

	Vector3 const& WatchPos()const { return pos; }
	Vector3 const& WatchScale()const { return scale; }
	Vector3 const& WatchRotation()const { return rotation; }
	Vector3 const& WatchLookDir()const { return lookDir; }
	Vector3 CalcForward()const {return quaternion.RotateVector(kBeyond);};

	inline void TranslatePosition(const Vector3& dstPos_)
	{
		pos = dstPos_;
		NotifyChanged();
	}

	inline void LookAt(const Vector3& dstDirection_)
	{
		lookDir = dstDirection_;
		needRotationUpdate = true;
		NotifyChanged();
	}

	inline void Rotate(const Vector3& dstRotation_)
	{
		rotation = dstRotation_;
		needRotationUpdate = true;
		NotifyChanged();
	}

	inline void ChangeScale(const Vector3& scale_)
	{
		scale = scale_;
		NotifyChanged();
	}

	inline void ChangeRotationInterpolationCoe(float dstCoe_)
	{
		rotationInterpolationCoe = dstCoe_;
		needRotationUpdate = true;
		NotifyChanged();
	}

	inline void Clear()
	{
		pos = {};
		rotation = {};
		lookDir = kBeyond;
		scale = { 1.0f,1.0f,1.0f };
		quaternion.Identity();
		rotationInterpolationCoe = 1.0f;
		hasTransformChanged = true;
		needRotationUpdate = true;
		updatedThisFrame = false;
		needOverrideBufferCnt = (UINT)ProjectConfig::Render::NumBuffer::kDoubleBuffer;
		worldMatrix = Matrix4x4{};
	}

	template<typename... ChildrenPtr>
	inline void BeParent(ChildrenPtr*... children_)
	{
		uint8_t length = sizeof...(children_);
		Transform* ary[] = { children_... };
		for (int i = 0;i < length;++i)
		{
			auto* child = children.emplace_back(ary[i]);
			child->BeChild(this);
		}
	}

	inline Vector3 const WatchWorldPos()const
	{
		return
		{
			worldMatrix.data.m[3][0],
			worldMatrix.data.m[3][1],
			worldMatrix.data.m[3][2],
		};
	}

	inline const Matrix4x4& WatchWorldMatrix()const
	{
		return worldMatrix;
	}

private:

	//アプリケーション側は触る必要ないので
	//トランスフォームを統括するものをフレンド登録
	friend class ModelContext;
	friend class GameObjectContext;


	//回転更新処理
	inline void RotationUpdate()
	{
		//ワールド空間の視線方向から基本姿勢を計算
		Quaternion baseQuaternion = Quaternion::CreateQuaternion(lookDir);

		//ワールド空間上のｙ軸
		Vector3 up = { 0,1,0 };
		//xとz軸は基本姿勢のローカル軸をワールド空間に変換する
		Vector3 right = baseQuaternion.RotateVector(kRight);
		Vector3 forward = baseQuaternion.RotateVector(kBeyond);

		//ワールド空間の向いている方向に対する追加回転
		Quaternion nextQuaternion = baseQuaternion;

		if (rotation.LengthSq() > 0.0f)
		{
			Quaternion pitch = Quaternion::CreateQuaternion(right, rotation.data.x);
			Quaternion yaw = Quaternion::CreateQuaternion(up, rotation.data.y);
			Quaternion roll = Quaternion::CreateQuaternion(forward, rotation.data.z);

			Quaternion additionalRotation = pitch.Multiply(yaw).Multiply(roll);

			nextQuaternion = baseQuaternion.Multiply(additionalRotation);
		}

		//回転補間
		quaternion = quaternion.Slerp(nextQuaternion, rotationInterpolationCoe);

		//一致していなければ、ワールド行列を更新する必要がある
		needRotationUpdate = !quaternion.NearlyEquals(nextQuaternion);

		if (needRotationUpdate)
		{
			NotifyChanged();
		}
	}

	inline void BeChild(Transform* parent_)
	{
		parent = parent_;
	}

	inline void BreakRelationship(Transform* dstChild_)
	{
		for (auto itr = children.begin();itr != children.end();++itr)
		{
			if ((*itr) && (*itr) == dstChild_)
			{
				(*itr)->parent = nullptr;
				(*itr) = nullptr;
			}
		}
	}

	inline void ResetFrameFlag()
	{
		updatedThisFrame = false;
	}

	inline void NotifyChanged()
	{
		if (hasTransformChanged) return;

		hasTransformChanged = true;

		for (auto* child : children)
		{
			if (child) child->NotifyChanged();
		}
	}


	void Update()
	{
		//既に更新処理をしていればリターン
		if (updatedThisFrame) return;
		updatedThisFrame = true;

		//親の更新処理を先に呼ぶ
		if (parent)
		{
			parent->Update();
			//親のトランスフォームが更新されたならこちらも変更しなくては
			hasTransformChanged |= parent->needOverrideBufferCnt == (UINT)ProjectConfig::Render::NumBuffer::kDoubleBuffer;
		}

		//回転クォータニオンの更新
		if (needRotationUpdate) RotationUpdate();

		///変更なしなら更新しない
		if (!hasTransformChanged) return;

		//スケール行列
		Matrix4x4 scaleMat = Matrix4x4::CreateScale(scale);
		//位置行列
		Matrix4x4 translationMat = Matrix4x4::CreateTranslation(pos);
		//回転行列
		Matrix4x4 rotationMat = quaternion.GetRotateMatrix();

		//SRT
		worldMatrix = scaleMat.GetMultiply(rotationMat.GetMultiply(translationMat));

		//ペアレント化しているなら
		if (parent) worldMatrix = worldMatrix.GetMultiply(parent->WatchWorldMatrix());

		//バッチング必要
		needOverrideBufferCnt = (UINT)ProjectConfig::Render::NumBuffer::kDoubleBuffer;
		hasTransformChanged = false;
	}

	//バッファに書き込むべきかどうか
	bool ShouldOverrideBuffer()const { return needOverrideBufferCnt; }
	
	//バッファ書き込み用ダーティカウントを１つ減らす
	void DecrementNeedOverrideBufferCnt()
	{

#ifdef _DEBUG

		ErrorMessageOutput::Assert::DetectError
		(
			needOverrideBufferCnt <= (UINT)ProjectConfig::Render::NumBuffer::kDoubleBuffer,
			"トランスフォームのダーティのインデックスがおかしい",
			"Transform.h"
		);
#endif 

		if (needOverrideBufferCnt > 0) needOverrideBufferCnt--;
	}

	//パラメーターデバッグ用
	void Debug();
};

