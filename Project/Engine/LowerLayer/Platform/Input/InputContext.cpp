#include "PreCompileHeader.h"
#include "InputContext.h"
#include "Runtime/InputInterface/InputInterface.h"
#include "Diplomat/InputContextDiplomat.h"
#include "Diplomat/ExecutionAgent/InputExecutionAgent.h"
#include "FSDispatcher/InputFSDispatcher.h"
#include "Diplomat/ToolLender/InputContextToolLender.h"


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

	fsDispatcher = std::make_unique<FSDispatcher>
	(
		proof_,
		*inputInterface
	);
	Logger::Log("Instantiate: FSDispatcher", fileName);


	diplomat = std::make_unique<InputContextDiplomat>
	(
		proof_,
		std::make_unique<ExecutionAgent>(proof_, *inputInterface,*fsDispatcher),
		std::make_unique<ToolLender>(proof_, inputInterface.get())
	);
	Logger::Log("Instantiate: InputContextDiplomat", fileName);
	Logger::Log("Instantiate: ExecutionAgent", fileName);
	Logger::Log("Instantiate: ToolLender", fileName);


	Logger::End("InputContext: Constructor");
}

InputContext::~InputContext()
{

}

