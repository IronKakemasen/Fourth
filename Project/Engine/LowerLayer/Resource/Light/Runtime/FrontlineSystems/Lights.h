#pragma once
#include "../../LightContext.h"
#include "../../../../../../Assets/Shared/StructuredBufferLightData.h"


template<Light::Type type>
class Lights
{
public:

	Lights(LightContext::NexusFieldProof proof_) 
	{
		lights.reserve(Light::LightTypeTraits<type>::kNumCreate);
	};

	auto* Add(std::unique_ptr<Light::LightClass<type>>&& light_)
	{
		auto* lightPtr = lights.emplace_back(std::move(light_)).get();
		numCreated++;

#ifdef _DEBUG

		ErrorMessageOutput::Assert::DetectError
		(
			numCreated <= Light::LightTypeTraits<type>::kNumCreate,
			Light::LightTypeTraits<type>::kName + "の作成数オーバー",
			"LightContainer.h"
		);

#endif // !_DEBUG

		return lightPtr;
	}

	auto const& WatchLights()const { return lights; }

private:

	std::vector<std::unique_ptr<Light::LightClass<type>>> lights;
	//作成数
	UINT numCreated{};
};
