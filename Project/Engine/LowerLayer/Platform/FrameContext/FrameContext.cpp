#include "PreCompileHeader.h"
#include "FrameContext.h"
#include "Runtime/FrameController/FrameController.h"
#include "Diplomat/FrameContextDiplomat.h"
#include "Diplomat/ExecutionAgent/FrameExecutionAgent.h"
#include "FSDispatcher/FrameFSDispatcher.h"


namespace
{
	auto const fileName = "FrameContext.cpp";
}

FrameContext::FrameContext(NexusFieldProof proof_)
{
	Logger::Entry("FrameContext: Constructor");
	
	
	frameController = std::make_unique<FrameController>(proof_);
	Logger::Log("Instantiate: frameController ", fileName);

	frontlineSystemsDispatcher = std::make_unique<FrontlineSystemsDispatcher>
	(
		proof_,
		*frameController
	);
	Logger::Log("Instantiate: FrontlineSystemsDispatcher ", fileName);


	diplomat = std::make_unique<FrameContextDiplomat>
	(
		proof_,
		std::make_unique<ExecutionAgent>(proof_, *frameController,*frontlineSystemsDispatcher)
	);
	Logger::Log("Instantiate: FrameContextDiplomat ", fileName);
	Logger::Log("Instantiate: ExecutionAgent ", fileName);



	Logger::End("FrameContext: Constructor");

}

FrameContext::~FrameContext()
{

}

