#include "PreCompileHeader.h"
#include "InputFrontlineSystems.h"
#include "InputMappingManager/InputMappingManager.h"
#include "MappedInput/MappedInput.h"

namespace
{
	auto const fileName = "InputFrontlineSystems.cpp";
}


InputContext::FrontlineSystems::FrontlineSystems
(
	NexusFieldProof proof_,
	InputInterface& inputInterface_
):inputInterface(inputInterface_)
{
	inputMappingManager = std::make_unique<InputMappingManager>(proof_);
	Logger::Log("Instantiate: InputMappingManager", fileName);

	mappedInput = std::make_unique<MappedInput>(proof_);
	Logger::Log("Instantiate: MappedInput", fileName);

}

InputContext::FrontlineSystems::~FrontlineSystems()
{

}

void InputContext::FrontlineSystems::Update()
{
	inputMappingManager->Update(*mappedInput);

}
