#pragma once
#include "../LightFrontlineSystems.h"


#include "../../../../../../../Assets/Shared/StructuredBufferLightData.h"

class LightContext::FrontlineSystems::LightContainer
{
public:

	LightContainer(NexusFieldProof proof_);


private:

	template<StructuredBufferLightData::Type type>
	struct Lights
	{
	private:
		using LightClass = StructuredBufferLightData::LightTypeTraits<type>::LightClassCPU;
	
	public:

		std::vector<std::unique_ptr<LightClass>> lights;

		void Reserve()
		{
			lights.reserve(StructuredBufferLightData::LightTypeTraits<type>::kNumCreate);
		}

		void Add(std::unique_ptr<LightClass>&& light_)
		{
			lights.emplace_back(std::move(light_));
		}
	};

	void Reserve();

	Lights<StructuredBufferLightData::Type::kDirectionalLight> dirLights;
	Lights<StructuredBufferLightData::Type::kPointLight> pointLights;
};

