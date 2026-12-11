#include "SceneDebugger.h"
#include "../../SceneLibrary/SceneLibrary.h"

//外部
#include "../../../../../LowerLayer/DebugSystem/Runtime/ImGuiDebugger/WorkspaceWindow/WorkspaceWindow.h"

void SceneContext::ScenePipeline::SceneController::SceneDebugger::WorkspaceWindow::ExpandDebugToolsInWindow
(
	SceneController& sceneController_,
	SceneLibrary& sceneLib_,
	SceneBehavior* curScene_
)
{
	//ワークスペースウィンドウに書き込んでいく
	ImGuiInterface::Window workspaceWindow
	(
		DebugContext::ImGuiDebugger::WorkspaceWindow::kWindowName,
		DebugContext::ImGuiDebugger::WorkspaceWindow::kWindowAttach
	);

	if (ImGuiInterface::BeginTabBarBool(DebugContext::ImGuiDebugger::WorkspaceWindow::kTabBarName))
	{
		if (ImGuiInterface::BeginTabItemBool("Scene"))
		{
            if (ImGuiInterface::BeginTabBarBool(DebugContext::ImGuiDebugger::WorkspaceWindow::kTabBarName))
            {
                if (ImGuiInterface::BeginTabItemBool("AllScene"))
                {
                    //シーン切り替え
                    ToolChangeScene
                    (
                        sceneController_,
                        sceneLib_,
                        curScene_
                    );

                    ImGuiInterface::EndTabItem();

                }

                ImGuiInterface::EndTabBar();

            }
            
            ImGuiInterface::EndTabItem();
		}

		ImGuiInterface::EndTabBar();
	}

}

void SceneContext::ScenePipeline::SceneController::SceneDebugger::WorkspaceWindow::ToolChangeScene
(
	SceneController& sceneController_,
	SceneLibrary& sceneLib_,
	SceneBehavior* curScene_
)
{
    auto const& sceneMap = sceneLib_.WatchLib();

    for (auto const& [sceneName, sceneBehavior] : sceneMap)
    {
        bool isCurrent = (sceneBehavior.get() == curScene_);

        if 
        (
            ImGuiInterface::RadioButtonBool
            (
                sceneName.c_str(),
                isCurrent ? 1 : 0,
                1
            )
        )
        {
            if (!isCurrent)
            {
                sceneController_.InputNextSceneName(sceneName);

                break;
            }
        }
    }
}
