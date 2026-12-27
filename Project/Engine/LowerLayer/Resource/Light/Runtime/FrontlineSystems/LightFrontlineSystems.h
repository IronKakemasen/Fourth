#pragma once
#include "../../LightContext.h"
#include "../../LightCreator/LightCreator.h"



class LightContext::FrontlineSystems
{
	template<Light::Type type>
	using LightClass = Light::LightTypeTraits<type>::LightClass;

	//作成したライトの保管場所。シーンにつき一つ。っていうかそもそもFrontlineSystems自体がそう
	class LightContainer;

public:

	FrontlineSystems(NexusFieldProof proof_, LightCreator& lightCreator_);
	~FrontlineSystems();

	//ライトのユニークを作成し、そのポインタを返す
	template<Light::Type type>
	auto* CreateLight()
	{
		auto lightUnique = lightCreator.CreateLightCPU<type>();
		auto* lightPtr = lightUnique.get();

		ImportLight<type>(std::move(lightUnique));

		return lightPtr;
	}


private:

	template<Light::Type type>
	void ImportLight(std::unique_ptr<LightClass<type>>&& light_);

	std::unique_ptr<LightContainer> lightContainer;
	LightCreator& lightCreator;

};

