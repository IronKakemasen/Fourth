#pragma once
#include "../../../../RenderStateComponent.h"
#include "../../../../../../Assets/Shared/Material.h"

class Model;
class Transform;
class Materials;

class GameObjectContext;

//モデルの入れ物的な。ゲームオブジェクトにアタッチできる
class ModelManiplater
{
public:

	struct GameObjectContextProof;

	struct Target
	{
		Target(Model* model_){ SetModel(model_);}

		friend class ModelManiplater;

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

	private:

		Model* model = nullptr;
	};

	ModelManiplater();
	
	void AddModel(Model* model_);
	Target& RefTarget(UINT index_);

	//デバッグ用
	void Debug(GameObjectContextProof proof_);

private:

	//操作対象たち
	std::deque<Target> targets;

	//デバッグ用
	template<Material::Type type>
	void DebugParams(Materials& materials_);

	void DebugCommons(Model* dst_);
};

struct ModelManiplater::GameObjectContextProof
{
private:

	friend class GameObjectContext;
	explicit GameObjectContextProof() = default;

};


template<>
void ModelManiplater::DebugParams<Material::Type::kStandard>(Materials& materials_);
template<>
void ModelManiplater::DebugParams<Material::Type::kGridLine>(Materials& materials_);
