#include "PreCompileHeader.h"
#include "LightContainer.h"

using namespace StructuredBufferLightData;

LightContext::FrontlineSystems::LightContainer::LightContainer(NexusFieldProof proof_)
{
	Reserve();
}


void LightContext::FrontlineSystems::LightContainer::Reserve()
{
	dirLights.Reserve();
	pointLights.Reserve();
}
