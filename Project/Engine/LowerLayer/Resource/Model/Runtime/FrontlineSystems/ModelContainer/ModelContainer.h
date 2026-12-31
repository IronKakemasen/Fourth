#pragma once
#include "../ModelFrontlineSystems.h"
#include "../RenderStateKey.h"
#include "../../../ModelStructure/Model.h"

class ModelContext::FrontlineSystems::ModelContainer
{
	//1.モデルのレンダーステートごとにコンテナに詰めて、PSOの切り替えコストを低減させる
	//2.モデルをstaticかdynamicかでコンテナを仕分ける。バッチング処理の効率化のため
	class ModelSeparator;

public:

	using SeparatedByRenderState = std::unordered_map<uint64_t, std::pair<RenderStateKey , std::vector<Model*>>>;

	struct Local_InitLicence;

	ModelContainer(NexusFieldProof proof_);
	~ModelContainer();


	//レンダーステート別に仕分けされたコンテナを見る
	auto const& WatchSeparatedByRenderState()const { return separatedByRenderState; }

	//modelCreatorが作成したモデル本体を格納
	template<Model::MeshUpdateType type>
	void Add(Local_InitLicence licence_, std::unique_ptr<Model>&& model_);

	//モデルのタイプ別に仕分けされたコンテナを見るため
	template<Model::MeshUpdateType type>
	std::vector<Model*>& RefSeparatedByModelType();

	template<Model::MeshUpdateType type>
	std::vector<Model*> const& WatchSeparatedByModelType()const;

	//ランタイムでPSO切り替えコストを低減させるために、モデルクラスをおなじrenderStateごとに分別する
	void SeparateModels(Local_InitLicence licence_);

#ifndef NDEBUG

	//デバッグ用
	std::map<std::string, Model*>& RefModelMapForDebug();

#endif

private:

	//モデルの本体が詰まってる
	std::vector<std::unique_ptr<Model>> container;

	//モデルがレンダーステートごとに分別されたコンテナ。
	//第一添え字は、Passで指定
	std::vector<SeparatedByRenderState> separatedByRenderState;

	//staticかdynamicかで仕分けられている
	std::array < std::vector<Model*>, (UINT)Model::MeshUpdateType::kCount > separatedByModelType;

#ifndef NDEBUG

	//デバッグ用
	std::map<std::string, Model*> modelMapForDebug;

	void RegisterModelPtr(std::string const& name_, Model* model_);

#endif // !NDEBUG


};

struct ModelContext::FrontlineSystems::ModelContainer::Local_InitLicence
{
private:

	friend class ModelContext::FrontlineSystems;
	explicit Local_InitLicence() = default;
};



