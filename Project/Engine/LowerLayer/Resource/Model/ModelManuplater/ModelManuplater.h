#pragma once
#include "../../../RenderStateComponent.h"
#include "../../../../../Assets/Shared/Material.h"

class Model;
class Transform;
class Materials;

class GameObjectContext;

//モデルの入れ物的な。ゲームオブジェクトにアタッチできる
class ModelManuplater
{
public:

	struct GameObjectContextProof;

	ModelManuplater();
	
	//操作するモデルをセットする
	void SetModel(Model* model_);

	//トランスフォーム(親)とモデルをペアリングする
	void FindParent(Transform& parent_);

	//上位レイヤーでモデルのパラメーターを弄るときに
	void ChangeBlendMode(RenderStateComponent::BlendMode dst_);
	void ChangeMaterialType(Material::Type dst_);
	void ChangeVisible(bool dst_);

	Materials& RefMaterials(size_t index_);
	std::span<Materials> RefMaterialsContainer();
	
	Transform& RefTransform(size_t index_);
	std::span<Transform> RefTransforms();


	//デバッグ用
	void Debug(GameObjectContextProof proof_);

private:

	Model* model = nullptr;
};

struct ModelManuplater::GameObjectContextProof
{
private:

	friend class GameObjectContext;
	explicit GameObjectContextProof() = default;

};
