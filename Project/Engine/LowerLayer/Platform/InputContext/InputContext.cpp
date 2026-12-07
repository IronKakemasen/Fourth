#include "PreCompileHeader.h"
#include "InputContext.h"
#include "InputInterface/InputInterface.h"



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


	Logger::End("InputContext: Constructor");

}

InputContext::~InputContext()
{

}

