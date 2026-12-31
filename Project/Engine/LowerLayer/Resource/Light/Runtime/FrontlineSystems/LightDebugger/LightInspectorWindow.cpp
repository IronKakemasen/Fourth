#include "LightDebugger.h"
#include "../LightContainer/LightContainer.h"
#include "../../../LightStructure/AllLightsInclude.h"




//外部
#include "../../../../../DebugSystem/DebugContextDiplomats.h"
#include "../../../../../DebugSystem/Runtime/ImGuiDebugger/InspectorWindow/InspectorWindow.h"

#include "StringProcessing/StringProcessing.h"


void LightContext::FrontlineSystems::LightDebugger::InspectorWindow::ShowLightParamInInspectorWindow
(
	LightContainer& lightContainer_,
	DebugContextDiplomat& debugContextDiplomat_
)
{
	//デバッグエージェントから現在、ヒエラルキーウィンドウでフォーカスしている名前を教えてもらう
	auto& debugAgent = debugContextDiplomat_.Access<DebugContext::ExecutionAgent>();
	auto const& currentFocusedName = debugAgent.WatchCurrentFocusedName<LightInterface>
		(DebugContext::ExecutionAgent::InspectorWindowWriterLicence{});

	//名前入ってなかったらリターン
	if (currentFocusedName.empty())
	{
		focusedLightName.clear();
		focusedLight = nullptr;
		return;
	}

	//検索して名前がヒットしなくてもリターン
	FindFocusedLight(lightContainer_, currentFocusedName);
	if (!focusedLight) return;

	ImGuiInterface::Window inspectorWindow
	(
		DebugContext::ImGuiDebugger::InspectorWindow::kWindowName,
		DebugContext::ImGuiDebugger::InspectorWindow::kWindowAttach
	);

	DebugLights();

}


void LightContext::FrontlineSystems::LightDebugger::InspectorWindow::FindFocusedLight
(
	LightContainer& lightContainer_, 
	std::string const& dstName_
)
{
	//カメラ名のキャッシュが空だったり、別のカメラ名が引数に来た時に検索する
	if (focusedLightName.size() == 0 || focusedLightName != dstName_)
	{
		focusedLightName = dstName_;

		auto const& lightMap = lightContainer_.RefLightMap();

		auto it = lightMap.find(dstName_);
		if (it == lightMap.end())
		{
			focusedLight = nullptr;
			return;
		}

		focusedLight = it->second;
	}

}

void LightContext::FrontlineSystems::LightDebugger::InspectorWindow::DebugLights()
{
	focusedLight->Debug();
}

