#include "PreCompileHeader.h"
#include "LightContainer.h"
#include "../../../LightStructure/AllLightsInclude.h"


using namespace Light;

LightContext::FrontlineSystems::LightContainer::LightContainer(NexusFieldProof proof_)
{
	Access<Type::kDirectionalLight>() = std::make_unique<Lights<Type::kDirectionalLight>>(proof_);
	Access<Type::kPointLight>() = std::make_unique<Lights<Type::kPointLight>>(proof_);
	Access<Type::kSpotLight>() = std::make_unique<Lights<Type::kSpotLight>>(proof_);
	Access<Type::kRectLight>() = std::make_unique<Lights<Type::kRectLight>>(proof_);

}

LightContext::FrontlineSystems::LightContainer::~LightContainer()
{

}

LightContext::FrontlineSystems::LightContainer::ContainersConstRef LightContext::FrontlineSystems::LightContainer::WatchContainers()const
{
	return std::tie
	(
		*std::get<std::unique_ptr<Lights<Type::kDirectionalLight>>>(containers),
		*std::get<std::unique_ptr<Lights<Type::kPointLight>>>(containers),
		*std::get<std::unique_ptr<Lights<Type::kSpotLight>>>(containers),
		*std::get<std::unique_ptr<Lights<Type::kRectLight>>>(containers)
	);
}

#ifndef NDEBUG

void LightContext::FrontlineSystems::LightContainer::RegisterLightPtr
(
	std::string const& name_,
	LightInterface* light_
)
{
	std::string nameCnv = name_ + "[" + std::to_string(lightMap.size()) + "]";

	lightMap[nameCnv] = light_;
	lightNameList.emplace_back(nameCnv);
}

#endif // NDEBUG

