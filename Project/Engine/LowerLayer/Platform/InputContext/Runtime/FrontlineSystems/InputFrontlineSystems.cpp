#include "PreCompileHeader.h"
#include "InputFrontlineSystems.h"
#include "InputMappingManager/InputMappingManager.h"
#include "MappedInput/MappedInput.h"

namespace
{
	auto const fileName = "InputMappingManager.cpp";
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
	Logger::Log("Instantiate: InputMappingManager", fileName);

}

InputContext::FrontlineSystems::~FrontlineSystems()
{

}
