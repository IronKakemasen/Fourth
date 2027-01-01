#include "PreCompileHeader.h"
#include "ModelCreator.h"
#include "ModelDescAssembler/ModelDescAssembler.h"

//外部
#include "../../Material/Diplomat/MaterialContextDiplomat.h"
#include "../../Material/Diplomat/ToolLender/MaterialToolLender.h"
#include "../../Material/Diplomat/ToolLender/MaterialToolLenderLicences.h"
#include "../../Material/MaterialAttacher/MaterialAttacher.h"


namespace
{
	auto const fileName = "ModelCreator.cpp";
}

using namespace StructuredBufferModelData;

ModelContext::ModelCreator::ModelCreator
(
	NexusFieldProof proof_,
	ModelSlotAllocator& slotAllocator_,
	TextureContextDiplomat& textureContextDiplomat_,
	MaterialContextDiplomat& materialContextDiplomat_
) 
{
	modelDescAssembler = std::make_unique<ModelDescAssembler>(proof_, slotAllocator_, textureContextDiplomat_);

	//materialAttacherを借りる
	auto& materialToolLender = materialContextDiplomat_.Access<MaterialContext::ToolLender>();
	MaterialContext::ToolLender::LicenceType<MaterialContext::MaterialAttacher> licence;
	materialAttacher = &materialToolLender.Lend<MaterialContext::MaterialAttacher>(licence);

}

ModelContext::ModelCreator::~ModelCreator()
{

}

template<Model::MeshUpdateType type>
std::vector<std::unique_ptr<Model>> ModelContext::ModelCreator::Create
(
	std::string const& modelFileName_,
	std::vector<RenderState> const& modelRenderStates_,
	UINT const numCreate_,
	std::string const& modelName_
)
{
	static_assert
	(
		type != Model::MeshUpdateType::kCount,
		"Model::MeshUpdateType::KCountを選択してんじゃない ModelCreator.cpp"
	);

#ifdef _DEBUG

	ErrorMessageOutput::Assert::DetectError
	(
		modelRenderStates_.size() > 0,
		"modelRenderStates_が入っていないようじゃ無理か",
		fileName
	);


#endif // _DEBUG

	//作成するモデルのユニーク
	std::vector<std::unique_ptr<Model>> modelUniques;
	modelUniques.reserve(numCreate_);

	//生成数。ネーミング用
	UINT numCreate{};

	for (UINT i = 0;i < numCreate_;++i)
	{
		//モデルの要素を組み立てる
		auto [modelConstants, meshletSize] = AssembleModelDescParts(modelFileName_);

		///一つのDescに詰める
		ModelDescription modelDesc
		(
			numCreate_ > 1 ? modelName_ + std::to_string(numCreate++) : modelName_,
			modelConstants,
			modelRenderStates_,
			meshletSize
		);

		//マテリアルの入れ物を作成し、該当マテリアルをアタッチする
		//サブメッシュ分用意する
		std::vector<Materials> materials;
		CreateMaterials
		(
			modelFileName_,
			materials,
			meshletSize.size(),
			modelRenderStates_
		);

		///モデルクラスのインスタンス化
		modelUniques.emplace_back
		(
			std::make_unique<Model>
			(
				modelDesc, 
				std::move(materials)
			)
		);
	}

	//レンダーステートキャッシュに登録
	renderStatesCache.append_range(modelRenderStates_);

	return modelUniques;
}

void ModelContext::ModelCreator::CreateMaterials
(
	std::string const& modelFileName_,
	std::vector<Materials>& dst_,
	size_t numMesh_,
	std::vector<RenderState> const& modelRenderStates_
)
{
	//マテリアルをサブメッシュ分も確保
	dst_.reserve(numMesh_);

	//アタッチするマテリアルタイプを調べるためのフラグ配列
	std::array<bool, Material::kNumParamExists> vaildatedMaterialFlags{};

	//どのマテリアルをアタッチするのか調べる
	for (auto const& renderState : modelRenderStates_)
	{
		for (auto const& materialType : renderState.materialTypes)
		{
#ifdef _DEBUG

			ErrorMessageOutput::Assert::DetectError
			(
				UINT(materialType) < Material::kNumParamExists,
				"アタッチできないマテリアルが選択されている",
				fileName
			);

#endif // _DEBUG

			//該当マテリアルタイプのフラグをオンに
			vaildatedMaterialFlags[UINT(materialType)] = true;
		}
	}

	//モデルにマテリアルの入れ物を作成し、マテリアルIDを割り当てる
	for (UINT k = 0;k < numMesh_;++k)
	{
		dst_.emplace_back(materialAttacher->CreateMaterials());
	}


	//マテリアル(マテリアルクラス)をアタッチする
	for (size_t i = 0;i < Material::kNumParamExists;++i)
	{
		//アタッチしていないマテリアルならスキップ
		if (!vaildatedMaterialFlags[i]) continue;

		//kStandardは例外的にモデルファイルに情報があるので分岐する
		if (i == (UINT)Material::Type::kStandard)
		{
			//ここに、モデルファイルから読み込んだマテリアルのデータを入れる
			std::vector<Material::StandardGPU> srcModelStandardGPU =
				modelDescAssembler->LoadModelMaterialData(modelFileName_);

			for (UINT k = 0;k < numMesh_;++k)
			{
				materialAttacher->Attach(dst_[k], Material::Type(i));
				//先ほど読み込んでおいたマテリアル情報を入力する
				*dst_[k].GetMaterialPtr<Material::Type::kStandard>() = srcModelStandardGPU[k];
			}
		}
		else
		{
			for (UINT k = 0;k < numMesh_;++k)
			{
				materialAttacher->Attach(dst_[k], Material::Type(i));
			}
		}
	}
}

std::vector<RenderState>const& ModelContext::ModelCreator::WatchRenderStateCache(AgentKey key_)const
{
	return renderStatesCache;
}

void ModelContext::ModelCreator::DeleteRenderStateCache(NexusFieldProof proof_ , AgentKey key_)
{
	renderStatesCache.clear();
	renderStatesCache.shrink_to_fit();
}


ModelContext::ModelCreator::ModelDescParts ModelContext::ModelCreator::AssembleModelDescParts
(
	std::string const& modelFileName_
)
{
	return modelDescAssembler->Assemble(modelFileName_);
}


template
std::vector<std::unique_ptr<Model>> ModelContext::ModelCreator::Create<Model::MeshUpdateType::kDynamic>
(
	std::string const& modelFileName_,
	std::vector<RenderState> const& modelRenderStates_,
	UINT const numCreate_,
	std::string const& modelName_
);

template
std::vector<std::unique_ptr<Model>> ModelContext::ModelCreator::Create<Model::MeshUpdateType::kStatic>
(
	std::string const& modelFileName_,
	std::vector<RenderState> const& modelRenderStates_,
	UINT const numCreate_,
	std::string const& modelName_
);
