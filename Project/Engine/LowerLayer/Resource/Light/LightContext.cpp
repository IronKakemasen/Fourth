#include "PreCompileHeader.h"
#include "LightContext.h"
#include "LightCreator/LightCreator.h"
#include "Runtime/LightDataBatcher/LightDataBatcher.h"
#include "LightContextDiplomats.h"
#include "FSDispatcher/LightFSDispatcher.h"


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

	fsDispatcher = std::make_unique<FSDispatcher>(proof_, *lightCreator);
	Logger::Log("Instantiate: FSDispatcher", fileName);

	diplomat = std::make_unique<LightContextDiplomat>
	(
		proof_,
		std::make_unique<ExecutionAgent>(proof_, *fsDispatcher, *lightDataBatcher)
	);
	Logger::Log("Instantiate: Diplomat", fileName);
	Logger::Log("Instantiate: ExecutionAgent", fileName);


	Logger::End("LightContext: Constructor");

}

LightContext::~LightContext()
{

}
