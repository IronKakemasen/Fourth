#include "PreCompileHeader.h"
#include "GameObjController.h"
#include "ObjDataLoader/ObjDataLoader.h"
#include "../GameObjLibrary/GameObjLibrary.h"
#include "ObjDebugger/ObjDebugger.h"



//外部
#include "../../../../../LowerLayer/DebugSystem/DebugContextDiplomats.h"


GameObjectContext::FrontlineSystems::GameObjController::GameObjController
(
	NexusFieldProof proof_
)
{
	objDebugger = std::make_unique<ObjDebugger>(proof_);
}

GameObjectContext::FrontlineSystems::GameObjController::~GameObjController()
{

}

void GameObjectContext::FrontlineSystems::GameObjController::Update
(
	ObjLibrary& objLibrary_,
	SceneRuntimeInterface& runtimeInterface_,
	SceneDebugInterface& debugInterface_,
	DebugContextDiplomat& debugContextDiplomat_
)
{
	RunAllGameObj(objLibrary_, runtimeInterface_, debugContextDiplomat_);
	//インスペクターウィンドウにフォーカスされているゲームオブジェクトの情報を表示
	objDebugger->ShowObjectInfoInInspector(debugContextDiplomat_, objLibrary_, debugInterface_);

}

void GameObjectContext::FrontlineSystems::GameObjController::RunAllGameObj
(
	ObjLibrary& objLibrary_,
	SceneRuntimeInterface& runtimeInterface_,
	[[maybe_unused]]DebugContextDiplomat& debugContextDiplomat_
)
{
#ifndef NDEBUG

	//ヒエラルキーウィンドウへ名前登録用
	//ヒエラルキーウィンドウにアクティブ・非アクティブのゲームオブジェクトを追加する
	//パファーマンスを優先したいのでこのメソッド内で名前を登録します
	auto& debugAgent = debugContextDiplomat_.Access<DebugContext::ExecutionAgent>();

	UINT objCnt{};
	auto const& objNameList = objLibrary_.WatchSortedObjContainerNameList();


#endif // !NDEBUG

	//全ゲームオブジェクトのAwake()とStart()を呼ぶ
	auto& sortedObjContainer = objLibrary_.RefSortedObjContainer();
	for (auto* obj : sortedObjContainer)
	{
		if (!obj->IsActive())
		{

#ifndef NDEBUG

			//ヒエラルキーウィンドウの非アクティブリストに追加
			debugAgent.AddToHierarchyWindowAsInActive<GameObjectBehavior>(objNameList[objCnt++]);

#endif // !NDEBUG

			continue;
		}


#ifndef NDEBUG

		//ヒエラルキーウィンドウのアクティブリストに追加
		debugAgent.AddToHierarchyWindowAsActive<GameObjectBehavior>(objNameList[objCnt++]);

#endif // !NDEBUG

		//ゲームオブジェクトの更新処理
		obj->Update(runtimeInterface_);

		auto* trans = obj->GetSystemPtr<Transform>();
		if (!trans) continue;

		//ゲームオブジェクトのトランスフォームの更新
		trans->Update();
	}
}

void GameObjectContext::FrontlineSystems::GameObjController::InitAllGameObj
(
	std::string const& sceneName_,
	ObjLibrary& objLibrary_,
	SceneInterfacesPtr sceneInterfacesPtr_
)
{
	//シーンが用意した初期化インターフェース
	auto& sceneInitInterface = *std::get<SceneInitInterface*>(sceneInterfacesPtr_);
	auto& sceneRuntimeInterface = *std::get<SceneRuntimeInterface*>(sceneInterfacesPtr_);


	//シーンのInit()が完了した後なので、この時点でそのシーンの
	//全てのゲームオブジェクト、モデルが作られたことになる
	
	//シーンファイルからオブジェの初期化に必要な情報を引っ張ってくる
	//オブジェクト更新優先順位リスト
	auto objPriorityList = ObjDataLoader::LoadUpdatePriority(sceneName_);

	//まずはゲームオブジェクトをソートする
	objLibrary_.Sort(objPriorityList);
	auto& sortedObjContainer = objLibrary_.RefSortedObjContainer();

	//全ゲームオブジェクトのAwake()とStart()を呼ぶ
	for (auto* obj : sortedObjContainer)
	{
		obj->Awake(sceneInitInterface);
	}

	for (auto* obj : sortedObjContainer)
	{
		obj->Start(sceneRuntimeInterface);
	}

}

void GameObjectContext::FrontlineSystems::GameObjController::ResetObjTransformFrameFlag(ObjLibrary& objLibrary_)
{
	auto& sortedObjContainer = objLibrary_.RefSortedObjContainer();

	//トランスフォームのフレームフラグ関連をリセットする
	for (auto* obj : sortedObjContainer)
	{
		if (!obj->IsActive())
		{
			continue;
		}

		auto* trans = obj->GetSystemPtr<Transform>();
		if (!trans) continue;

		//更新1フレームガードをリセット
		trans->ResetFrameFlag();
		//冒頭の減算でカウンタが2になるのは、今フレームで再計算されたときだけにする
		trans->DecrementNeedOverrideBufferCnt();
	}
}

void GameObjectContext::FrontlineSystems::GameObjController::Reset
(
	ObjLibrary& objLibrary_,
	SceneRuntimeInterface& runtimeInterface_
)
{
	auto& sortedObjContainer = objLibrary_.RefSortedObjContainer();

	for (auto* obj : sortedObjContainer)
	{
		obj->Reset(runtimeInterface_);
	}

	Logger::ConsoleLog<Logger::kSystemLike>("Reset All GameObj");
}

