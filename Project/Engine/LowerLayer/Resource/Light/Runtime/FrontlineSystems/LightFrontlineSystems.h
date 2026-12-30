#pragma once
#include "../../LightContext.h"
#include "../../LightCreator/LightCreator.h"

class DebugContextDiplomat;

class LightContext::FrontlineSystems
{
	class LightDebugger;

public:

	//作成したライトの保管場所。シーンにつき一つ。っていうかそもそもFrontlineSystems自体がそう
	class LightContainer;

	FrontlineSystems(NexusFieldProof proof_, LightCreator& lightCreator_);
	~FrontlineSystems();

	void Update(DebugContextDiplomat& debugContextDiplomat_);

	//ライトのユニークを作成し、そのポインタを返す
	template<Light::Type type>
	auto* CreateLight(std::string const& name_)
	{
		auto lightUnique = lightCreator.CreateLightCPU<type>();
		auto* lightPtr = lightUnique.get();

		ImportLight<type>(std::move(lightUnique), name_);

		return lightPtr;
	}

	LightContainer const* WatchLightContainer()const;

private:

	template<Light::Type type>
	void ImportLight(std::unique_ptr<Light::LightClass<type>>&& light_, std::string const& name_);

	std::unique_ptr<LightContainer> lightContainer;
	std::unique_ptr<LightDebugger> lightDebugger;
	LightCreator& lightCreator;

};

