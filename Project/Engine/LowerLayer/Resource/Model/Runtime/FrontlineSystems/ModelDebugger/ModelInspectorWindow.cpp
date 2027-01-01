#include "ModelDebugger.h"
#include "../ModelContainer/ModelContainer.h"


//外部
#include "../../../../../DebugSystem/DebugContextDiplomats.h"
#include "../../../../../DebugSystem/Runtime/ImGuiDebugger/InspectorWindow/InspectorWindow.h"


void ModelContext::FrontlineSystems::ModelDebugger::InspectorWindow::ShowModelParamInInspectorWindow
(
	ModelContainer& modelContainer_,
	DebugContextDiplomat& debugContextDiplomat_
)
{

#ifndef NDEBUG

	//デバッグエージェントから現在、ヒエラルキーウィンドウでフォーカスしている名前を教えてもらう
	auto& debugAgent = debugContextDiplomat_.Access<DebugContext::ExecutionAgent>();
	auto const& currentFocusedName = debugAgent.WatchCurrentFocusedName<Model>
		(DebugContext::ExecutionAgent::InspectorWindowWriterLicence{});

	//名前入ってなかったらリターン
	if (currentFocusedName.empty())
	{
		focusedModelName.clear();
		focusedModel = nullptr;
		return;
	}

	//検索して名前がヒットしなくてもリターン
	FindFocusedModel(modelContainer_, currentFocusedName);
	if (!focusedModel) return;

	ImGuiInterface::Window inspectorWindow
	(
		DebugContext::ImGuiDebugger::InspectorWindow::kWindowName,
		DebugContext::ImGuiDebugger::InspectorWindow::kWindowAttach
	);

	DebugModel();

#endif
}

void ModelContext::FrontlineSystems::ModelDebugger::InspectorWindow::FindFocusedModel
(
	ModelContainer& modelContainer_,
	std::string const& dstName_
)
{
#ifndef NDEBUG

	//名前のキャッシュが空だったり、別の名前が引数に来た時だけ検索する
	if (focusedModelName.size() == 0 || focusedModelName != dstName_)
	{
		focusedModelName = dstName_;

		auto const& modelMap = modelContainer_.RefModelMapForDebug();
		auto it = modelMap.find(dstName_);
		if (it == modelMap.end())
		{
			focusedModel = nullptr;
			return;
		}
		focusedModel = it->second;
	}

#endif

}

void ModelContext::FrontlineSystems::ModelDebugger::InspectorWindow::DebugModel()
{
	focusedModel->Debug();
}
