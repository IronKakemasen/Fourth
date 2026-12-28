#pragma once
#include "../LightFrontlineSystems.h"
#include "../Lights.h"


class LightContext::FrontlineSystems::LightContainer
{
public:

	using ContainersConstRef = std::tuple
	<
		Lights<Light::Type::kDirectionalLight> const&,
		Lights<Light::Type::kPointLight> const&
	>;

	LightContainer(NexusFieldProof proof_);
	~LightContainer();


	template<Light::Type type>
	void Import(std::unique_ptr<Light::LightClass<type>>&& light_)
	{
		Access<type>()->Add(std::move(light_));
	}

	ContainersConstRef WatchContainers()const;

private:

	template<Light::Type type>
	auto& Access() { return std::get<std::unique_ptr<Lights<type>>>(containers); }

	using Containers = std::tuple
	<
		std::unique_ptr<Lights<Light::Type::kDirectionalLight>>,
		std::unique_ptr<Lights<Light::Type::kPointLight>>
	>;

	Containers containers;
};


