#pragma once
#include "../../LightStructure/AllLightsFwd.h"


#include "../../../../../../Assets/Shared/StructuredBufferLightData.h"

class GameObjectContext;

class LightManipulator
{
	template<LightConcept Light>
	struct Target
	{
		Target(Light* lightPtr_):light(lightPtr_){ assert(light); }

		Light* light = nullptr;
	};

public:

	struct GameObjectContextProof;

	template<LightConcept Light>
	void AddLight(Light* lightPtr_)
	{
		RefTargets<Light>().emplace_back(lightPtr_);
	}

	template<LightConcept Light>
	auto& RefLight(UINT index_)
	{
		auto& targets = RefTargets<Light>();

#ifdef _DEBUG

		ErrorMessageOutput::Assert::DetectError
		(
			index_ < targets.size(),
			"インデックスオーバー: RefLight()",
			"LightManipulator.h"
		);

#endif // _DEBUG

		return *RefTargets<Light>()[index_].light;
	}

	//デバッグ用
	void Debug(GameObjectContextProof proof_);


private:

	template<LightConcept Light>
	auto& RefTargets() { return std::get<std::deque<Target<Light>>>(targetsTuple); }

	template<Light::Type type>
	void DebugLights();

	std::tuple
	<
		std::deque<Target<DirectionalLight>>,
		std::deque<Target<PointLight>>,
		std::deque<Target<SpotLight>>,
		std::deque<Target<RectLight>>

	>targetsTuple;

};

struct LightManipulator::GameObjectContextProof
{
private:

	friend class GameObjectContext;
	explicit GameObjectContextProof() = default;

};


