#include "PreCompileHeader.h"
#include "LightDataBatcher.h"

using namespace StructuredBufferLightData;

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
