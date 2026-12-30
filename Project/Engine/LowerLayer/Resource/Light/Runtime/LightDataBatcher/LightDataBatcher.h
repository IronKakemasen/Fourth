#pragma once
#include "../../Runtime/FrontlineSystems/LightContainer/LightContainer.h"

class UploadStructuredBuffer;

class LightContext::LightDataBatcher
{
public:

	LightDataBatcher(NexusFieldProof proof_);

	void SetBufferIDArr
	(
		NexusFieldProof proof_,
		std::array<BufferUniqueID, (UINT)Light::Type::kCount> const& idArr_
	);

	//ライトのバッチング処理。シーンで使用されているLightContainerを参照する
	void Batch
	(
		AgentKey key_,
		FrontlineSystems::LightContainer::ContainersConstRef const& containers_,
		UINT const frameIndex_,
		BufferContextDiplomat& bufferContextDiplomat_
	);

	//各種ライトのアクティブ数をルートコンスタンツでRenderContextに送ってもらうため
	std::array<UINT, (UINT)Light::Type::kCount> WatchNumLightsAreActivate(AgentKey key_)const;

private:

	template<Light::Type type>
	void BatchLightData
	(
		FrontlineSystems::LightContainer::ContainersConstRef const& containers_,
		UINT const frameIndex_,
		BufferContextDiplomat& bufferContextDiplomat_
	);

	template<Light::Type type>
	auto const& WatchLights(FrontlineSystems::LightContainer::ContainersConstRef const& containers_)const
	{
		auto const& lightContainer = std::get<Lights<type> const&>(containers_);
		return lightContainer.WatchLights();
	}

	template<Light::Type type>
	UINT& StartBatching() 
	{
		batchInfoArr[(UINT)type].numBatched = 0;

		return batchInfoArr[(UINT)type].numBatched;
	}

	struct BatchInfo
	{
		UploadStructuredBuffer* GetBuf(BufferContextDiplomat& bufferContextDiplomat_);

		//ライトデータの書き込み先バッファID
		BufferUniqueID dstWriteInBufID;
		//そのフレームでバッチングしたライトの個数
		//これをGPUへルートコンスタンツで送ってもらえれば、シェーダーでアクティブ分岐をなくせる。はず
		UINT numBatched{};
	};

	std::array<BatchInfo, (UINT)Light::Type::kCount> batchInfoArr;

};


template<>
void LightContext::LightDataBatcher::BatchLightData<Light::Type::kDirectionalLight>
(
	FrontlineSystems::LightContainer::ContainersConstRef const& containers_,
	UINT const frameIndex_,
	BufferContextDiplomat& bufferContextDiplomat_
);
template<>
void LightContext::LightDataBatcher::BatchLightData<Light::Type::kPointLight>
(
	FrontlineSystems::LightContainer::ContainersConstRef const& containers_,
	UINT const frameIndex_,
	BufferContextDiplomat& bufferContextDiplomat_
);
template<>
void LightContext::LightDataBatcher::BatchLightData<Light::Type::kSpotLight>
(
	FrontlineSystems::LightContainer::ContainersConstRef const& containers_,
	UINT const frameIndex_,
	BufferContextDiplomat& bufferContextDiplomat_
);
template<>
void LightContext::LightDataBatcher::BatchLightData<Light::Type::kRectLight>
(
	FrontlineSystems::LightContainer::ContainersConstRef const& containers_,
	UINT const frameIndex_,
	BufferContextDiplomat& bufferContextDiplomat_
);
