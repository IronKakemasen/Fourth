#include "PreCompileHeader.h"
#include "ObjDebugger.h"
#include "../../GameObjLibrary/GameObjLibrary.h"



//外部
#include "../../../../../../LowerLayer/DebugSystem/DebugContextDiplomats.h"
#include "../../../../../../LowerLayer/DebugSystem/Runtime/ImGuiDebugger/InspectorWindow/InspectorWindow.h"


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
	[[maybe_unused]]ObjLibrary& objLibrary_,
	[[maybe_unused]]SceneDebugInterface& debugInterface_
)
{

#ifndef NDEBUG

	//デバッグエージェントから現在、ヒエラルキーウィンドウでフォーカスしている名前を教えてもらう
	auto& debugAgent = debugContextDiplomat_.Access<DebugContext::ExecutionAgent>();
	auto const& currentFocusedName = debugAgent.WatchCurrentFocusedName<GameObjectBehavior>
		(DebugContext::ExecutionAgent::InspectorWindowWriterLicence{});

	//名前入ってなかったらリターン
	if (currentFocusedName.size() == 0)
	{
		dstObjIndex_name.first = kInvalid;
		dstObjIndex_name.second.clear();
		return;
	}

	//検索して名前がヒットしなくてもリターン
	if (!FindFocusedObjName(currentFocusedName, objLibrary_)) return;
	
	ImGuiInterface::Window inspectorWindow
	(
		DebugContext::ImGuiDebugger::InspectorWindow::kWindowName,
		DebugContext::ImGuiDebugger::InspectorWindow::kWindowAttach
	);


	//対象のフォーカスされたゲームオブジェクト
	auto* dstObj = AccessObj(objLibrary_);

	//まずはゲームオブジェクト共通のパラメータのデバッグ表示
	CommonDebug(dstObj);

	//次にアタッチしたシステム群
	DebugAttachableSystem<Transform>(dstObj);
	DebugAttachableSystem<ModelManipulator>(dstObj);
	DebugAttachableSystem<LightManipulator>(dstObj);

	//次に固有のパラメータ
	CallObjDebugFunc(dstObj, debugInterface_);

#endif // !NDEBUG

}

GameObjectBehavior* GameObjectContext::FrontlineSystems::GameObjController::ObjDebugger::AccessObj(ObjLibrary& objLibrary_)
{
	return objLibrary_.RefSortedObjContainer()[dstObjIndex_name.first];
}


void GameObjectContext::FrontlineSystems::GameObjController::ObjDebugger::CallObjDebugFunc(GameObjectBehavior* obj_, SceneDebugInterface& debugInterface_)
{
	if (ImGuiInterface::TreeNodeBool("Unique"))
	{
		obj_->Debug(debugInterface_);

		ImGuiInterface::TreePop();
	}
}


void GameObjectContext::FrontlineSystems::GameObjController::ObjDebugger::CommonDebug(GameObjectBehavior* obj_)
{
	ImGuiInterface::Checkbox("IsActive", reinterpret_cast<bool&>(obj_->status));
	ImGuiInterface::Separator();
	ImGuiInterface::Separator();
}

template<>
void GameObjectContext::FrontlineSystems::GameObjController::ObjDebugger::DebugAttachableSystem<Transform>(GameObjectBehavior* obj_)
{
	auto* transform = obj_->GetSystemPtr<Transform>();
	if (!transform) return;

	transform->Debug();
}

template<>
void GameObjectContext::FrontlineSystems::GameObjController::ObjDebugger::DebugAttachableSystem<ModelManipulator>(GameObjectBehavior* obj_)
{
	auto* modelManipulator = obj_->GetSystemPtr<ModelManipulator>();
	if (!modelManipulator) return;
	
	modelManipulator->Debug(ModelManipulator::GameObjectContextProof{});
}

template<>
void GameObjectContext::FrontlineSystems::GameObjController::ObjDebugger::DebugAttachableSystem<LightManipulator>(GameObjectBehavior* obj_)
{
	auto* lightManipulator = obj_->GetSystemPtr<LightManipulator>();
	if (!lightManipulator) return;

	lightManipulator->Debug(LightManipulator::GameObjectContextProof{});
}

bool GameObjectContext::FrontlineSystems::GameObjController::ObjDebugger::FindFocusedObjName
(
	std::string const& dst_,
	ObjLibrary& objLibrary_
)
{
	bool hasFound = true;

	//該当ゲームオブジェクトを検索用名簿
	auto const& nameList = objLibrary_.WatchSortedObjContainerNameList();

	//名簿から、該当オブジェクトのインデックスを検索。送られてきた名前とキャッシュとして保存しておいた
	//インデックスが範囲外だった場合(シーン切り替えなどで)または
	//そのインデックスの指す名前が一致していなかった
	//場合は再建策する
	if (dstObjIndex_name.first >= nameList.size() || nameList[dstObjIndex_name.first] != dst_ )
	{

		//名前があるか探す
		auto itr = std::find(nameList.begin(), nameList.end(), dst_);
		//見つかった場所のインデックスを計算
		if (itr != nameList.end())
		{
			dstObjIndex_name.first = (UINT)std::distance(nameList.begin(), itr);
			dstObjIndex_name.second = (*itr);
		}
		else
		{
			hasFound = false;
		}
	}

	return hasFound;
}
