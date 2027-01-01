#include "LightDebugger.h"
#include "../LightContainer/LightContainer.h"
#include "../../../LightStructure/AllLightsInclude.h"


//外部
#include "../../../../../DebugSystem/DebugContextDiplomats.h"

void LightContext::FrontlineSystems::LightDebugger::HierarchyWindow::RegisterLightName
(
	LightContainer& lightContainer_, 
	DebugContextDiplomat& debugContextDiplomat_
)
{
#ifndef NDEBUG

	//デバッグエージェントでヒエラルキーウィンドウにカメラの名前を登録する
	auto& debugAgent = debugContextDiplomat_.Access<DebugContext::ExecutionAgent>();

	auto const& lightMap = lightContainer_.RefLightMap();
	for (auto const& [name, light] : lightMap)
	{
		if (!light) continue;

		if (light->IsActive()) 
		{
			debugAgent.AddToHierarchyWindowAsActive<LightInterface>(name);
		}
		else
		{
			debugAgent.AddToHierarchyWindowAsInActive<LightInterface>(name);
		}
	}

#endif

}

