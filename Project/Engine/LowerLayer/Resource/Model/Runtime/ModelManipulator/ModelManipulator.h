#pragma once
#include "../../../../RenderStateComponent.h"
#include "../../../../../../Assets/Shared/Material.h"

class Model;
class Transform;
class Materials;

class GameObjectContext;

//モデルの入れ物的な。ゲームオブジェクトにアタッチできる
class ModelManipulator
{
	struct Target
	{
		friend class ModelManipulator;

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

		Target(Model* model_) :model(model_) { assert(model); }
		Model* model = nullptr;
	};

public:

	struct GameObjectContextProof;

	ModelManipulator();
	
	void AddModel(Model* model_);
	void AddModels(std::vector<Model*>& models_);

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

struct ModelManipulator::GameObjectContextProof
{
private:

	friend class GameObjectContext;
	explicit GameObjectContextProof() = default;

};


template<>
void ModelManipulator::DebugParams<Material::Type::kStandard>(Materials& materials_);
template<>
void ModelManipulator::DebugParams<Material::Type::kGridLine>(Materials& materials_);
