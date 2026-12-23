#include "SceneDebugger.h"
#include "../../SceneLibrary/SceneLibrary.h"



//外部
#include "../../../../../../LowerLayer/DebugSystem/DebugContextDiplomats.h"

void SceneContext::ScenePipeline::SceneController::SceneDebugger::MiniWindow::ResetCurScene
(
	SceneController& sceneController_,
	SceneLibrary& sceneLib_,
	SceneBehavior* curScene_,
	DebugContextDiplomat& debugContextDiplomat_
)
{
	//debugContextの代行役にアクセス
	auto& debugAgent = debugContextDiplomat_.Access<DebugContext::ExecutionAgent>();

	//ミニウィンドウのリセットボタンを押されたら、現在シーンのリセットを行う(実際にやる場所はべつ)
	if (debugAgent.ConsumeResetRequest(DebugContext::ExecutionAgent::RelatedMiniWindowProof{}))
	{
		auto const& sceneMap = sceneLib_.WatchLib();

		//現在シーンとアドレスを比較して名前を取得
		for (auto const& [name , scene ]: sceneMap)
		{
			if (curScene_ == scene.get())
			{
				sceneController_.InputNextSceneName(name);
				break;
			}
		}
	}

}
