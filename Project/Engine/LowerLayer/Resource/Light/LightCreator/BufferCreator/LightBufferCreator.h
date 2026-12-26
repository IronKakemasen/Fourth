#pragma once
#include "../LightCreator.h"
#include "../../../../../../Assets/Shared/StructuredBufferLightData.h"

//メモ(毎度のごとくややこしい…)
//1.各種ライト配列のUploadStructuredBufferを作成する
//2.それら配列バッファのSrvheapIndexをまとめた、LightSrvIndicesのUploadStructuredBufferを作成。
//3.「2」のバッファのSrvHeapIndexのグローバル定数バッファを作成
//4.「1」のバッファIDを返す

class UploadStructuredBuffer;

class LightContext::LightCreator::BufferCreator
{
	//ライトの配列バッファ
	using LightArrBuf = std::pair<BufferUniqueID, UploadStructuredBuffer*>;
	//その配列
	using LightArrBufArr = std::array<LightArrBuf, (UINT)StructuredBufferLightData::Type::kCount>;

	struct Output
	{
		//各種ライトのバッファID配列。ランタイムでバッチングするため必要
		std::array<BufferUniqueID, (UINT)StructuredBufferLightData::Type::kCount> lightBufIDArr;
	};

	static Output Create(BufferContextDiplomat& bufferContextDiplomat_);
	
private:

	friend class LightCreator;

	template<StructuredBufferLightData::Type type>
	struct LightTypeTraits;	

	//ライト配列のバッファを作成して、そのIDを返す。たぶんライトデータをバッチング処理するクラスが受け取る
	template<StructuredBufferLightData::Type type>
	static LightArrBuf CreateLightArrBuffer(BufferContextDiplomat& bufferContextDiplomat_);

	//ライト配列バッファのSrvHeapIndex群のバッファを作成
	static UploadStructuredBuffer* CreateLightSrvIndicesBuf
	(
		LightArrBufArr const& lightArrBufArr_,
		BufferContextDiplomat& bufferContextDiplomat_
	);

	//そのsrvIndexの定数バッファを作成
	static void CreateLightSrvIndicesBufSrv_CBuffer
	(
		UploadStructuredBuffer* lightSrvIndicesBuf_,
		BufferContextDiplomat& bufferContextDiplomat_
	);

};


template<>
struct LightContext::LightCreator::BufferCreator::LightTypeTraits<StructuredBufferLightData::Type::kDirectionalLight>
{
	using LightClass = typename StructuredBufferLightData::DirectionalLightGPU;
	static constexpr UINT kNumCreate = (UINT)ProjectConfig::Render::BufferSize::kDirectionalLight;
	static inline std::string const kName = "DirLightArr";
};

template<>
struct LightContext::LightCreator::BufferCreator::LightTypeTraits<StructuredBufferLightData::Type::kPointLight>
{
	using LightClass = typename StructuredBufferLightData::PointLightGPU;
	static constexpr UINT kNumCreate = (UINT)ProjectConfig::Render::BufferSize::kPointLight;
	static inline std::string const kName = "PointLightArr";
};

