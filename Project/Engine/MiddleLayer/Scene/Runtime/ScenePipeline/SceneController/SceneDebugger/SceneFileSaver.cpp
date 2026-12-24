#include "SceneDebugger.h"
#include "../../SceneDataIOHelper/SceneDataIOHelper.h"


//外部
#include "../../../../../../LowerLayer/Platform/Input/Diplomat/InputContextDiplomat.h"
#include "../../../../../../LowerLayer/Platform/Input/Diplomat/ToolLender/InputContextToolLender.h"
#include "../../../../../../LowerLayer/Platform/Input/Diplomat/ToolLender/InputToolLenderLicences.h"
#include "../../../../../../LowerLayer/Platform/Input/Runtime/InputInterface/InputInterface.h"


void SceneContext::ScenePipeline::SceneController::SceneDebugger::FileSaver::Update
(
	SceneDataIOHelper& sceneDataIOHelper_,
	InputContextDiplomat& inputContextDiplomat_
)
{

}

void SceneContext::ScenePipeline::SceneController::SceneDebugger::FileSaver::SaveSceneFile
(
	SceneDataIOHelper& sceneDataIOHelper_,
	InputContextDiplomat& inputContextDiplomat_
)
{
	//InputContextからinputInterfaceをかりる
	auto& inputInterface = 
	inputContextDiplomat_.Access<InputContext::ToolLender>().Lend<InputContext::InputInterface>
		(InputContext::ToolLender::Licence<InputContext::InputInterface>{});

	////Cntr + S で稼働中シーンのファイルをすべてセーブする
	//if(inputInterface.DetectKey<InputTag::InputDetection::kRelease>)

}

