#include "PreCompileHeader.h"
#include "LightFrontlineSystems.h"
#include "LightContainer/LightContainer.h"

namespace
{
	auto const fileName = "LightFrontlineSystems.cpp";
}


LightContext::FrontlineSystems::FrontlineSystems(NexusFieldProof proof_, LightCreator& lightCreator_)
:lightCreator(lightCreator_)
{
	lightContainer = std::make_unique<LightContainer>(proof_);
	Logger::Log("Instantiate: LightContainer", fileName);
}

LightContext::FrontlineSystems::~FrontlineSystems()
{

}
