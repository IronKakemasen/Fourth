#include "PreCompileHeader.h"
#include "LightFrontlineSystems.h"
#include "LightContainer/LightContainer.h"
#include "../../LightStructure/AllLightsInclude.h"
#include "LightDebugger/LightDebugger.h"


namespace
{
	auto const fileName = "LightFrontlineSystems.cpp";
}

using namespace Light;


LightContext::FrontlineSystems::FrontlineSystems(NexusFieldProof proof_, LightCreator& lightCreator_)
:lightCreator(lightCreator_)
{
	lightContainer = std::make_unique<LightContainer>(proof_);
	Logger::Log("Instantiate: LightContainer", fileName);

	lightDebugger = std::make_unique<LightDebugger>(proof_);
	Logger::Log("Instantiate: lightDebugger", fileName);

}

LightContext::FrontlineSystems::~FrontlineSystems()
{

}

void LightContext::FrontlineSystems::Update(DebugContextDiplomat& debugContextDiplomat_)
{
	lightDebugger->Debug(*lightContainer, debugContextDiplomat_);
}


template<Type type>
void LightContext::FrontlineSystems::ImportLight(std::unique_ptr<LightClass<type>>&& light_, std::string const& name_)
{
	lightContainer->Import<type>(std::move(light_),name_);
}

LightContext::FrontlineSystems::LightContainer const* LightContext::FrontlineSystems::WatchLightContainer()const
{
	return lightContainer.get();
}


template
void LightContext::FrontlineSystems::ImportLight<Type::kDirectionalLight>
(
	std::unique_ptr<LightClass<Type::kDirectionalLight>>&& light_,
	std::string const& name_
);
template
void LightContext::FrontlineSystems::ImportLight<Type::kPointLight>
(
	std::unique_ptr<LightClass<Type::kPointLight>>&& light_,
	std::string const& name_
);
template
void LightContext::FrontlineSystems::ImportLight<Type::kSpotLight>
(
	std::unique_ptr<LightClass<Type::kSpotLight>>&& light_,
	std::string const& name_
);
template
void LightContext::FrontlineSystems::ImportLight<Type::kRectLight>
(
	std::unique_ptr<LightClass<Type::kRectLight>>&& light_,
	std::string const& name_
);
