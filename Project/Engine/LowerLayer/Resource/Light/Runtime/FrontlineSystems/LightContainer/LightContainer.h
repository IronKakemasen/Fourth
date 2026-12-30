#pragma once
#include "../LightFrontlineSystems.h"
#include "../Lights.h"


class LightContext::FrontlineSystems::LightContainer
{
public:

	using ContainersConstRef = std::tuple
	<
		Lights<Light::Type::kDirectionalLight> const&,
		Lights<Light::Type::kPointLight> const&,
		Lights<Light::Type::kSpotLight> const&,
		Lights<Light::Type::kRectLight> const&
	>;

	LightContainer(NexusFieldProof proof_);
	~LightContainer();


	template<Light::Type type>
	void Import(std::unique_ptr<Light::LightClass<type>>&& light_,std::string const& name_)
	{
		auto* lightPtr = Access<type>()->Add(std::move(light_));

#ifndef NDEBUG

		RegisterLightPtr
		(
			!name_.empty() ? name_: Light::LightTypeTraits<type>::kName,
			reinterpret_cast<LightInterface*>(lightPtr)
		);
#endif
	}

	ContainersConstRef WatchContainers()const;

#ifndef NDEBUG

	std::vector<std::string> const& WatchNameList()const { return lightNameList; }
	std::map<std::string, LightInterface*>& RefLightMap() { return lightMap; }

#endif

private:

	template<Light::Type type>
	auto& Access() { return std::get<std::unique_ptr<Lights<type>>>(containers); }

	using Containers = std::tuple
	<
		std::unique_ptr<Lights<Light::Type::kDirectionalLight>>,
		std::unique_ptr<Lights<Light::Type::kPointLight>>,
		std::unique_ptr<Lights<Light::Type::kSpotLight>>,
		std::unique_ptr<Lights<Light::Type::kRectLight>>
	>;

#ifndef NDEBUG

	std::map<std::string, LightInterface*> lightMap;
	std::vector<std::string> lightNameList;

	void RegisterLightPtr(std::string const& name_, LightInterface* light_);

#endif // NDEBUG

	Containers containers;
};


