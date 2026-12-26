#pragma once
#include "../../LightContext.h"


#include "../../../../../../Assets/Shared/StructuredBufferLightData.h"

class LightContext::LightDataBatcher
{
public:

	LightDataBatcher(NexusFieldProof proof_);

	void SetBufferIDArr
	(
		NexusFieldProof proof_,
		std::array<BufferUniqueID, (UINT)StructuredBufferLightData::Type::kCount> const& idArr_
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

	std::array<BatchInfo, (UINT)StructuredBufferLightData::Type::kCount> batchInfoArr;

};

