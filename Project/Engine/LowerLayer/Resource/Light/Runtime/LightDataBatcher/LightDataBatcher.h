#pragma once
#include "../../LightContext.h"
#include "../../LightStructure/AllLightsFwd.h"

#include "../../../../../../Assets/Shared/StructuredBufferLightData.h"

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
		TupleLightsConstRef const& tupleLights_,
		UINT const frameIndex_,
		BufferContextDiplomat& bufferContextDiplomat_
	);



private:

	struct BatchInfo
	{
		//ライトデータの書き込み先バッファID
		BufferUniqueID dstWriteInBufID;
		//そのフレームでバッチングしたライトの個数
		//これをGPUへルートコンスタンツで送ってもらえれば、シェーダーでアクティブ分岐をなくせる。はず
		UINT numBatched{};
	};

	std::array<BatchInfo, (UINT)Light::Type::kCount> batchInfoArr;

};

