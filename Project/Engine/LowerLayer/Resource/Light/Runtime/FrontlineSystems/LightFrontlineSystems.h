#pragma once
#include "../../LightContext.h"
#include "../../LightCreator/LightCreator.h"



class LightContext::FrontlineSystems
{
	template<StructuredBufferLightData::Type type>
	using LightClass = StructuredBufferLightData::LightTypeTraits<type>::LightClassCPU;

	//作成したライトの保管場所。シーンにつき一つ。っていうかそもそもFrontlineSystems自体がそう
	class LightContainer;

public:

	FrontlineSystems(NexusFieldProof proof_, LightCreator& lightCreator_);
	~FrontlineSystems();

	//ライトのユニークを作成し、そのポインタを返す
	template<StructuredBufferLightData::Type type>
	auto* CreateLightCPU()
	{
		auto lightUnique = lightCreator.CreateLightCPU<type>();
		auto* lightPtr = lightUnique.get();

		ImportLight<type>(std::move(lightUnique));

		return lightPtr;
	}


private:

	template<StructuredBufferLightData::Type type>
	void ImportLight(std::unique_ptr<LightClass<type>>&& light_);

	std::unique_ptr<LightContainer> lightContainer;
	LightCreator& lightCreator;

};

