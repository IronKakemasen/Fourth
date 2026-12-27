#include "PreCompileHeader.h"
#include "LightContainer.h"
#include "../../../LightStructure/AllLightsInclude.h"


using namespace Light;

LightContext::FrontlineSystems::LightContainer::LightContainer(NexusFieldProof proof_)
{
	ReserveContainerCapacity();
}


void LightContext::FrontlineSystems::LightContainer::ReserveContainerCapacity()
{
	std::apply
	(
		[](auto&... containers) 
		{
			(containers.Reserve(), ...);
		}, 
		this->containers
	);
}

TupleLightsConstRef LightContext::FrontlineSystems::LightContainer::WatchLightsContainer()const
{
	auto lightsTuple = std::apply
	(
		[](auto const&... containers)
		{
			return std::tie
			(
				containers.WatchLights()...
			);
		},
		containers
	);

	return lightsTuple;
}
