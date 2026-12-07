#include "PreCompileHeader.h"
#include "InputContext.h"
#include "InputInterface/InputInterface.h"
#include "InputContextDiplomat/InputContextDiplomat.h"
#include "InputContextDiplomat/InputExecutionAgent/InputExecutionAgent.h"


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


	diplomat = std::make_unique<InputContextDiplomat>
	(
		proof_,
		std::make_unique<ExecutionAgent>(proof_, *inputInterface)
	);
	Logger::Log("Instantiate: InputContextDiplomat", fileName);
	Logger::Log("Instantiate: ExecutionAgent", fileName);



	Logger::End("InputContext: Constructor");

}

InputContext::~InputContext()
{

}

