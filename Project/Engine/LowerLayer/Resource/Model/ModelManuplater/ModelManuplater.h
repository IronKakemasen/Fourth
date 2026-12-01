#pragma once
#include "../../../RenderStateComponent.h"
#include "../../../../../Assets/Shared/Material.h"

class Model;
class Transform;
class Materials;

//モデルの入れ物的な。ゲームオブジェクトにアタッチできる
class ModelManuplater
{
public:

	ModelManuplater();
	
	//操作するモデルをセットする
	void SetModel(Model* model_);

	//トランスフォーム(親)とモデルをペアリングする
	void BeChild(Transform& parent_);

	//上位レイヤーでモデルのパラメーターを弄るときに
	void ChangeBlendMode(RenderStateComponent::BlendMode dst_);
	void ChangeMaterialType(Material::Type dst_);
	void ChangeVisible(bool dst_);

	Materials& RefMaterials(size_t index_);
	std::span<Materials> RefMaterialsContainer();
	
	Transform& RefTransform(size_t index_);
	std::span<Transform> RefTransforms();


private:

	Model* model = nullptr;
};

