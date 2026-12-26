#include "PreCompileHeader.h"
#include "LightContext.h"
#include "LightCreator/LightCreator.h"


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


	lightCreator = std::make_unique<LightCreator>(proof_, bufferContextDiplomat_);
	Logger::Log("Instantiate: lightCreator", fileName);


	Logger::End("LightContext: Constructor");

}

LightContext::~LightContext()
{

}
