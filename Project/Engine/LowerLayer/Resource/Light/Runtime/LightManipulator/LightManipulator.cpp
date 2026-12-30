#include "PreCompileHeader.h"
#include "LightManipulator.h"
#include "../../LightStructure/AllLightsInclude.h"


//外部
#include "ImGuiInterface.h"


void LightManipulator::Debug(GameObjectContextProof proof_)
{
	if (ImGuiInterface::TreeNodeBool("LightManipulator"))
	{
		DebugLights<Light::Type::kDirectionalLight>();
		DebugLights<Light::Type::kPointLight>();
		DebugLights<Light::Type::kSpotLight>();
		DebugLights<Light::Type::kRectLight>();

		ImGuiInterface::TreePop();
	}
}

template<Light::Type type>
void LightManipulator::DebugLights()
{
	auto& targets = RefTargets<Light::LightClass<type>>();

	//操作対象のライトを所持していなかったらリターン
	if (targets.empty()) return;

	UINT cnt{};
	for (auto& target : targets)
	{
		auto& param = target.light->lightParam;
		std::string treeName = Light::LightTypeTraits<type>::kName + "[" + std::to_string(cnt++) + "]";

		if (ImGuiInterface::TreeNodeBool(treeName.c_str()))
		{
			target.light->Debug();

			ImGuiInterface::TreePop();
		}
	}
}

template
void LightManipulator::DebugLights<Light::Type::kDirectionalLight>();
template
void LightManipulator::DebugLights<Light::Type::kSpotLight>();
template
void LightManipulator::DebugLights<Light::Type::kPointLight>();
template
void LightManipulator::DebugLights<Light::Type::kRectLight>();
