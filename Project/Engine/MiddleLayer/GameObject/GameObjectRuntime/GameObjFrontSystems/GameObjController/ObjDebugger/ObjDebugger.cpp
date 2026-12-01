#include "PreCompileHeader.h"
#include "ObjDebugger.h"
#include "../../GameObjLibrary/GameObjLibrary.h"



//外部
#include "ImGuiInterface.h"
#include "../../../../../../LowerLayer/DebugSystem/DebugContextDiplomats.h"
#include "../../../../../../LowerLayer/DebugSystem/ImGuiDebugger/InspectorWindow/InspectorWindow.h"
#include "../../../../../../LowerLayer/DebugSystem/ImGuiDebugger/ImGuiInterface/ImGuiInterface.h"


using namespace ProjectConfig;

GameObjectContext::FrontlineSystems::GameObjController::ObjDebugger::ObjDebugger
(
	NexusFieldProof proof_
)
{

}



void GameObjectContext::FrontlineSystems::GameObjController::ObjDebugger::ShowObjectInfoInInspector
(
	[[maybe_unused]]DebugContextDiplomat& debugContextDiplomat_,
	[[maybe_unused]]ObjLibrary& objLibrary_
)
{

#ifndef NDEBUG

	auto& debugAgent = debugContextDiplomat_.Access<DebugContext::ExecutionAgent>();
	auto const& currentFocusedNameTag = 
		debugAgent.WatchCurrentFocusedNameTag(DebugContext::ExecutionAgent::InspectorWindowWriterLicence{});

	//ゲームオブジェクトをフォーカスしているのか
	if (currentFocusedNameTag.first == DebugContext::ImGuiDebugger::InspectorDealClasses::kGameObject)
	{
		//名前は入っているか
		if (currentFocusedNameTag.second.size() > 0)
		{
			//該当ゲームオブジェクトを検索用名簿
			auto const& nameList = objLibrary_.WatchSortedObjContainerNameList();
			//ソートされたオブジェコンテナ
			auto& sortedObjContaier = objLibrary_.RefSortedObjContainer();

			//名前があるか探す
			auto itr = std::find(nameList.begin(), nameList.end(), currentFocusedNameTag.second);
			//見つかった場所のインデックスを計算
			size_t index{};
			if (itr != nameList.end()) index = std::distance(nameList.begin(), itr);
			else return;


			ImGuiInterface::Window inspectorWindow
			(
				DebugContext::ImGuiDebugger::InspectorWindow::kWindowName,
				DebugContext::ImGuiDebugger::InspectorWindow::kWindowAttach
			);

			auto const nameCnv = "\"" + (*itr) + "\"";
			ImGuiInterface::Text(nameCnv.c_str());



		}
	}

#endif // !NDEBUG

}

