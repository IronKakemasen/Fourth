#include "PreCompileHeader.h"
#include "LightCreator.h"
#include "BufferCreator/LightBufferCreator.h"
#include "../Runtime/LightDataBatcher/LightDataBatcher.h"


LightContext::LightCreator::LightCreator
(
	NexusFieldProof proof_,
	LightDataBatcher& lightDataBatcher_,
	BufferContextDiplomat& bufferContextDiplomat_
)
{
	auto output = BufferCreator::Create(bufferContextDiplomat_);
	lightDataBatcher_.SetBufferIDArr(proof_, output.lightBufIDArr);

}

