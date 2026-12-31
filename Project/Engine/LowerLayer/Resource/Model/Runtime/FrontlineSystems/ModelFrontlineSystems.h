#pragma once
#include "../../CreateModelTools/ModelCreator.h"


struct RenderStateKey;
class DebugContextDiplomat;


class ModelContext::FrontlineSystems
{
	class ModelDebugger;

public:

	//モデルのコンテナ。シーン1つにつき1こ。モデルの本体、renderState別と、
	//modelType別に分類されたコンテナも持つ
	class ModelContainer;
	
	FrontlineSystems(NexusFieldProof proof_, ModelCreator& modelCreator_);
	
	~FrontlineSystems();
	
	//モデル作成し、そのポインタを返す
	template<Model::MeshUpdateType type>
	std::vector<Model*> CreateModel
	(
		std::string const& modelFileName_,
		std::vector<RenderState> const& modelRenderStates_,
		UINT const numCreate_,
		std::string const& modelName_
	)
	{
		return AddModel<type>
		(
			modelCreator.Create<type>
			(
				modelFileName_,
				modelRenderStates_,
				numCreate_,
				modelName_
			)
		);
	}

	//モデルのトランスフォームのアップデート
	template<Model::MeshUpdateType modelType>
	void UpdateModelTransform();
	
	//モデルのトランスフォームの更新フラグをリセットする
	template<Model::MeshUpdateType modelType>
	void ResetModelTransformFrameFlag();
	
	//モデルコンテナの分別を行う
	void SeparateModels();

	//デバッグ表示(ヒエラルキー、インスペクター)の更新
	void Update(DebugContextDiplomat& debugContextDiplomat_);
	
	ModelContainer const* WatchModelContainer()const;

private:

	template<Model::MeshUpdateType modelType>
	std::vector<Model*> AddModel(std::vector<std::unique_ptr<Model>>&& modelUniques_);
	
	std::unique_ptr<ModelContainer> modelContainer;
	std::unique_ptr<ModelDebugger> modelDebugger;
	
	ModelCreator& modelCreator;
};

