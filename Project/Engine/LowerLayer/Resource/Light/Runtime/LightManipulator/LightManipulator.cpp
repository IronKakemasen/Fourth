#include "PreCompileHeader.h"
#include "LightManipulator.h"
#include "../../LightStructure/AllLightsInclude.h"


//外部
#include "ImGuiInterface.h"


void LightManipulator::Debug(GameObjectContextProof proof_)
{
	if (ImGuiInterface::TreeNodeBool("LightManipulator"))
	{
		auto& dirTargets = RefTargets<DirectionalLight>();
		auto& pointTargets = RefTargets<PointLight>();
		
		//操作対象のライトを所持していなかったらリターン
		if (dirTargets.empty() && pointTargets.empty())
		{
			ImGuiInterface::Text("No Light Have been Set");
			ImGuiInterface::TreePop();
			
			return;
		}

		//ディレクショナルライト
		UINT dirCnt{};
		for (auto& target : dirTargets)
		{
			auto& param = target.light->lightParam;
			std::string treeName = "DirectionalLight[" + std::to_string(dirCnt++) + "]";
			
			if (ImGuiInterface::TreeNodeBool(treeName.c_str()))
			{
				target.light->Debug();

				ImGuiInterface::TreePop();
			}
		}

		//ポイントライト
		UINT pointCnt{};
		for (auto& target : pointTargets)
		{
			auto& param = target.light->lightParam;
			std::string treeName = "PointLight[" + std::to_string(pointCnt++) + "]";
			
			if (ImGuiInterface::TreeNodeBool(treeName.c_str()))
			{
				target.light->Debug();

				ImGuiInterface::TreePop();
			}
		}

		ImGuiInterface::TreePop();
	}
}
