#include "PreCompileHeader.h"
#include "ObjDebugger.h"
#include "../../GameObjLibrary/GameObjLibrary.h"



//外部
#include "ImGuiInterface.h"
#include "../../../../../../LowerLayer/DebugSystem/DebugContextDiplomats.h"
#include "../../../../../../LowerLayer/DebugSystem/ImGuiDebugger/InspectorWindow/InspectorWindow.h"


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

	auto& debugAgent = debugContextDiplomat_.Access<DebugContext::ExecutionAgent>();
	auto const& currentFocusedNameTag = 
		debugAgent.WatchCurrentFocusedNameTag(DebugContext::ExecutionAgent::InspectorWindowWriterLicence{});

	//そもそもゲームオブジェクトをフォーカスしていないなかったり、
	//名前入ってなかったらリターン
	if
	(
		currentFocusedNameTag.first != DebugContext::ImGuiDebugger::InspectorDealClasses::kGameObject ||
		currentFocusedNameTag.second.size() == 0
	)
	{
		dstObjIndex_name.first = kInvalid;
		return;
	}

	//検索して名前がヒットしなくてもリターン
	if (!FindFocusedObjName(currentFocusedNameTag.second, objLibrary_)) return;
	
	ImGuiInterface::Window inspectorWindow
	(
		DebugContext::ImGuiDebugger::InspectorWindow::kWindowName,
		DebugContext::ImGuiDebugger::InspectorWindow::kWindowAttach
	);

	//名前表示
	ImGuiInterface::Text(dstObjIndex_name.second.c_str());

	//対象のフォーカスされたゲームオブジェクト
	auto* dstObj = AccessObj(objLibrary_);

	//まずはゲームオブジェクト共通のパラメータのデバッグ表示
	CommonDebug(dstObj);

	//次に固有のパラメータ
	CallObjDebugFunc(dstObj, debugInterface_);

	//次にアタッチしたシステム群
	DebugAttachableSystem<Transform>(dstObj);

#endif // !NDEBUG

}

GameObjectBehavior* GameObjectContext::FrontlineSystems::GameObjController::ObjDebugger::AccessObj(ObjLibrary& objLibrary_)
{
	return objLibrary_.RefSortedObjContainer()[dstObjIndex_name.first];
}

void GameObjectContext::FrontlineSystems::GameObjController::ObjDebugger::ResetThisFramework(GameObjectBehavior* obj_)
{


}

void GameObjectContext::FrontlineSystems::GameObjController::ObjDebugger::CallObjDebugFunc(GameObjectBehavior* obj_, SceneDebugInterface& debugInterface_)
{
	obj_->Debug(debugInterface_);
}


void GameObjectContext::FrontlineSystems::GameObjController::ObjDebugger::CommonDebug(GameObjectBehavior* obj_)
{
	ImGuiInterface::Checkbox("IsActive", reinterpret_cast<bool&>(obj_->status));
}


template<>
void GameObjectContext::FrontlineSystems::GameObjController::ObjDebugger::DebugAttachableSystem<Transform>(GameObjectBehavior* obj_)
{
	auto* transform = obj_->GetSystemPtr<Transform>();
	if (!transform) return;

	if (ImGuiInterface::TreeNodeBool("Transform"))
	{
		ImGuiInterface::DragVector3("Position", transform->pos);
		ImGuiInterface::DragVector3("LookDirection", transform->lookDir);
		ImGuiInterface::DragVector3("Rotation", transform->rotation);
		ImGuiInterface::DragVector3("Scale", transform->scale);
		ImGuiInterface::Slider("rotation", transform->rotationInterpolationCoe, 0.0f, 1.0f);

		ImGuiInterface::TreePop();

		//フォーカスしている間は、トランスフォームのダーティフラグを常にオンにする
		transform->NotifyChanged();
		transform->needRotationUpdate = true;

	}
}

template<>
void GameObjectContext::FrontlineSystems::GameObjController::ObjDebugger::DebugAttachableSystem<ModelManuplater>(GameObjectBehavior* obj_)
{

}

bool GameObjectContext::FrontlineSystems::GameObjController::ObjDebugger::FindFocusedObjName
(
	std::string const& dst_,
	ObjLibrary& objLibrary_
)
{
	bool hasFound = true;

	//名簿から、該当オブジェクトのインデックスを検索
	//初回検索かどうかはここでわかる
	if (dstObjIndex_name.first == kInvalid)
	{
		//該当ゲームオブジェクトを検索用名簿
		auto const& nameList = objLibrary_.WatchSortedObjContainerNameList();
		//ソートされたオブジェコンテナ
		auto& sortedObjContaier = objLibrary_.RefSortedObjContainer();

		//名前があるか探す
		auto itr = std::find(nameList.begin(), nameList.end(), dst_);
		//見つかった場所のインデックスを計算
		if (itr != nameList.end())
		{
			dstObjIndex_name.first = (UINT)std::distance(nameList.begin(), itr);
			dstObjIndex_name.second = "\"" + (*itr) + "\"";

			auto* obj = AccessObj(objLibrary_);
		}
		else
		{
			hasFound = false;
		}
	}

	return hasFound;
}
