#pragma once
#include "../../LightContext.h"
#include "../../LightCreator/LightCreator.h"



class LightContext::FrontlineSystems
{
public:

	//作成したライトの保管場所。シーンにつき一つ。っていうかそもそもFrontlineSystems自体がそう
	class LightContainer;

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

	LightContainer const* WatchLightContainer()const;

private:

	template<Light::Type type>
	void ImportLight(std::unique_ptr<Light::LightClass<type>>&& light_);

	std::unique_ptr<LightContainer> lightContainer;
	LightCreator& lightCreator;

};

