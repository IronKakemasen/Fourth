#include "PreCompileHeader.h"
#include "LightContext.h"
#include "LightCreator/LightCreator.h"
#include "Runtime/LightDataBatcher/LightDataBatcher.h"

namespace
{
	auto const fileName = "LightContext.cpp";
}

LightContext::LightContext
(
	NexusFieldProof proof_,
	BufferContextDiplomat& bufferContextDiplomat_
)
{
	Logger::Entry("LightContext: Constructor");

	lightDataBatcher = std::make_unique<LightDataBatcher>(proof_);
	Logger::Log("Instantiate: lightDataBatcher", fileName);

	lightCreator = std::make_unique<LightCreator>(proof_,*lightDataBatcher, bufferContextDiplomat_);
	Logger::Log("Instantiate: lightCreator", fileName);


	Logger::End("LightContext: Constructor");

}

LightContext::~LightContext()
{

}
