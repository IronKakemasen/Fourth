#include "PreCompileHeader.h"
#include "InputContext.h"
#include "Runtime/InputInterface/InputInterface.h"
#include "Diplomat/InputContextDiplomat.h"
#include "Diplomat/ExecutionAgent/InputExecutionAgent.h"
#include "InputFSDispatcher/InputFSDispatcher.h"



namespace
{
	auto const fileName = "InputContext.cpp";
}

InputContext::InputContext
(
	NexusFieldProof proof_,
	WindowContextDiplomat& windowContextDiplomat_
)
{
	Logger::Entry("InputContext: Constructor");

	inputInterface = std::make_unique<InputInterface>
	(
		proof_,
		windowContextDiplomat_
	);
	Logger::Log("Instantiate: InputInterface", fileName);

	frontlineSystemsDispatcher = std::make_unique<FrontlineSystemsDispatcher>
	(
		proof_,
		*inputInterface
	);
	Logger::Log("Instantiate: FrontlineSystemsDispatcher", fileName);


	diplomat = std::make_unique<InputContextDiplomat>
	(
		proof_,
		std::make_unique<ExecutionAgent>(proof_, *inputInterface,*frontlineSystemsDispatcher)
	);
	Logger::Log("Instantiate: InputContextDiplomat", fileName);
	Logger::Log("Instantiate: ExecutionAgent", fileName);



	Logger::End("InputContext: Constructor");
}

InputContext::~InputContext()
{

}

