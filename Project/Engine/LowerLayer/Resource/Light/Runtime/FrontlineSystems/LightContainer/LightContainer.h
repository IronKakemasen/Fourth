#pragma once
#include "../LightFrontlineSystems.h"


class LightContext::FrontlineSystems::LightContainer
{
public:

	LightContainer(NexusFieldProof proof_);

	template<Light::Type type>
	void Import
	(
		std::unique_ptr<LightClass<type>>&& light_
	)
	{
		std::get<Lights<type>>(containers).Add(std::move(light_));
	}

	TupleLightsConstRef WatchLightsContainer()const;

private:

	template<Light::Type type>
	struct Lights
	{	
		void Reserve()
		{
			lights.reserve(Light::LightTypeTraits<type>::kNumCreate);
		}

		void Add(std::unique_ptr<LightClass<type>>&& light_)
		{
			lights.emplace_back(std::move(light_));
			numCreated++;

#ifdef _DEBUG

			ErrorMessageOutput::Assert::DetectError
			(
				numCreated <= Light::LightTypeTraits<type>::kNumCreate,
				Light::LightTypeTraits<type>::kName + "の作成数オーバー",
				"LightContainer.h"
			);

#endif // !_DEBUG

		}

		auto const& WatchLights()const { return lights; }

	private:

		std::vector<std::unique_ptr<LightClass<type>>> lights;

		//作成数
		UINT numCreated{};
	};

	void ReserveContainerCapacity();

	std::tuple
	<
		Lights<Light::Type::kDirectionalLight>,
		Lights<Light::Type::kPointLight>
	>containers;
};

