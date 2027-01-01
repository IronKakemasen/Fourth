#include "ModelDebugger.h"
#include "../ModelContainer/ModelContainer.h"


//外部
#include "../../../../../DebugSystem/DebugContextDiplomats.h"


void ModelContext::FrontlineSystems::ModelDebugger::HierarchyWindow::RegisterModelName
(
	ModelContainer& modelContainer_,
	DebugContextDiplomat& debugContextDiplomat_
)
{

#ifndef NDEBUG

	auto& debugAgent = debugContextDiplomat_.Access<DebugContext::ExecutionAgent>();
	auto const& modelMap = modelContainer_.RefModelMapForDebug();

	for (auto const& [name, model] : modelMap)
	{
		if (!model) continue;

		//表示中ならアクティブ、非表示ならインアクティブとして登録
		if (model->changeableParams.isVisible)
		{
			debugAgent.AddToHierarchyWindowAsActive<Model>(name);
		}
		else
		{
			debugAgent.AddToHierarchyWindowAsInActive<Model>(name);
		}
	}

#endif // !NDEBUG

}
