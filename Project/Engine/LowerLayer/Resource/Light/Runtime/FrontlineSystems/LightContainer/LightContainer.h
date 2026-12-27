#pragma once
#include "../LightFrontlineSystems.h"


#include "../../../../../../../Assets/Shared/StructuredBufferLightData.h"

class LightContext::FrontlineSystems::LightContainer
{
public:

	LightContainer(NexusFieldProof proof_);

	template<StructuredBufferLightData::Type type>
	void Import
	(
		std::unique_ptr<LightClass<type>>&& light_
	)
	{
		std::get<Lights<type>>(containers).Add(std::move(light_));
	}

	template<StructuredBufferLightData::Type type>
	auto const& WatchLightContainer()const
	{
		return *std::get<type>(containers).lights;
	}

private:

	template<StructuredBufferLightData::Type type>
	struct Lights
	{
	private:
	
	public:

		std::vector<std::unique_ptr<LightClass<type>>> lights;

		void Reserve()
		{
			lights.reserve(StructuredBufferLightData::LightTypeTraits<type>::kNumCreate);
		}

		void Add(std::unique_ptr<LightClass<type>>&& light_)
		{
			lights.emplace_back(std::move(light_));
			numCreated++;

#ifndef _DEBUG

			ErrorMessageOutput::Assert::DetectError
			(
				numCreated <= StructuredBufferLightData::LightTypeTraits<type>::kNumCreate,
				StructuredBufferLightData::LightTypeTraits<type>::kName + "の作成数オーバー",
				"LightContainer.h"
			);

#endif // !_DEBUG

		}

	private:

		//作成数
		UINT numCreated{};
	};

	void ReserveContainerCapacity();

	std::tuple
	<
		Lights<StructuredBufferLightData::Type::kDirectionalLight>,
		Lights<StructuredBufferLightData::Type::kPointLight>
	>containers;
};

