#include "PreCompileHeader.h"
#include "LightCreator.h"
#include "BufferCreator/LightBufferCreator.h"

LightContext::LightCreator::LightCreator
(
	NexusFieldProof proof_,
	BufferContextDiplomat& bufferContextDiplomat_
)
{
	BufferCreator::Create(bufferContextDiplomat_);
}

