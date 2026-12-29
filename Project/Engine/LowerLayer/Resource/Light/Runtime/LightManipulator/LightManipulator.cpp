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

		//色をVector4に替えて編集する
		auto editColor = [](char const* label_, Vector3& color_)
		{
			Vector4<float> col{ color_.data.x, color_.data.y, color_.data.z, 1.0f };
			ImGuiInterface::ColorEdit4(label_, col);
			color_ = Vector3(col.x, col.y, col.z);
		};

		//ディレクショナルライト
		UINT dirCnt{};
		for (auto& target : dirTargets)
		{
			auto& param = target.light->lightParam;
			std::string treeName = "DirectionalLight[" + std::to_string(dirCnt++) + "]";
			
			if (ImGuiInterface::TreeNodeBool(treeName.c_str()))
			{
				ImGuiInterface::Checkbox("IsActive", param.isActive);
				ImGuiInterface::DragVector3("Direction", param.dir);
				editColor("Color", param.color);
				ImGuiInterface::Slider("Intensity", param.intensity, 0.0f, 10.0f);
				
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
				ImGuiInterface::Checkbox("IsActive", param.isActive);
				ImGuiInterface::DragVector3("WorldPos", param.worldPos, 0.025f);
				editColor("Color", param.color);
				ImGuiInterface::Slider("Intensity", param.intensity, 0.0f, 10.0f);
				ImGuiInterface::Slider("Radius", param.radius, 0.0f, 1000.0f);
				
				ImGuiInterface::TreePop();
			}
		}

		ImGuiInterface::TreePop();
	}
}
