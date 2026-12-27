#include "PreCompileHeader.h"
#include "LightDataBatcher.h"

using namespace Light;

LightContext::LightDataBatcher::LightDataBatcher(NexusFieldProof proof_)
{

}

void LightContext::LightDataBatcher::SetBufferIDArr
(
	NexusFieldProof proof_,
	std::array<BufferUniqueID, (UINT)Type::kCount> const& idArr_
)
{
	for (UINT i{};i < (UINT)Type::kCount;++i)
	{
		batchInfoArr[i].dstWriteInBufID = idArr_[i];
	}
}

void LightContext::LightDataBatcher::Batch
(
	AgentKey key_,
	TupleLightsConstRef const& tupleLights_,
	UINT const frameIndex_,
	BufferContextDiplomat& bufferContextDiplomat_
)
{

}

