#pragma once
#include "../../LightContext.h"

class LightContext::FrontlineSystems
{
	//作成したライトの保管場所。シーンにつき一つ。っていうかそもそもFrontlineSystems自体がそう
	class LightContainer;

public:

	FrontlineSystems(NexusFieldProof proof_, LightCreator& lightCreator_);
	~FrontlineSystems();

private:

	std::unique_ptr<LightContainer> lightContainer;

	LightCreator& lightCreator;

};

