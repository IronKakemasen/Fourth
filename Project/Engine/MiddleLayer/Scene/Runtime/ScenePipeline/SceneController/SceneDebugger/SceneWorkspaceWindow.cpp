#include "SceneDebugger.h"
#include "../../SceneLibrary/SceneLibrary.h"
#include "../../SceneDataIOHelper/SceneDataIOHelper.h"


//外部
#include "../../../../../../LowerLayer/DebugSystem/Runtime/ImGuiDebugger/WorkspaceWindow/WorkspaceWindow.h"

void SceneContext::ScenePipeline::SceneController::SceneDebugger::WorkspaceWindow::ExpandDebugToolsInWindow
(
	SceneController& sceneController_,
	SceneLibrary& sceneLib_,
	SceneBehavior* curScene_,
    SceneDataIOHelper& sceneDataIOHelper_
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
                    ToolChangeScene(sceneController_, sceneLib_, curScene_);

                    ImGuiInterface::EndTabItem();
                }

                if (ImGuiInterface::BeginTabItemBool("JsonFiles"))
                {
                    //シーン保存
                    SaveSceneFiles(sceneController_, sceneDataIOHelper_);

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
            if (isCurrent) continue;

            sceneController_.InputNextSceneName(sceneName);
            break;
        }
    }
}

void SceneContext::ScenePipeline::SceneController::SceneDebugger::WorkspaceWindow::SaveSceneFiles
(
    SceneController& sceneController_,
    SceneDataIOHelper& sceneDataIOHelper_
) 
{
    auto const& allSceneJsonNames = sceneDataIOHelper_.WatchAllSceneJsonNames();

    for (auto const& [sceneName, jsonFileNames] : allSceneJsonNames)
    {
        ImGuiInterface::TextColored
        (
            ImGuiInterface::Color<ImGuiInterface::kGreen>(),
            ("\""  + sceneName + "\"").c_str()
        );

        for (auto const& jsonFileName : jsonFileNames)
        {
            if (!Miyajison::Get()->IsDirty(jsonFileName))
            {
                continue;
            }

            dirtyList.emplace_back(jsonFileName);
        }

        if (!dirtyList.empty())
        {
            if (ImGuiInterface::Button(("SaveScene##" + sceneName).c_str()))
            {
                sceneDataIOHelper_.SaveScene(sceneName);
            }

            ImGuiInterface::BeginChild(("##" + sceneName).c_str());

            for (auto const& dirtyFile : dirtyList)
            {
                ImGuiInterface::Text(dirtyFile.c_str());
                ImGuiInterface::SameLine();

                if (ImGuiInterface::Button(("Save##" + dirtyFile).c_str()))
                {
                    sceneDataIOHelper_.Save(dirtyFile);
                }
            }

            ImGuiInterface::EndChild();
        }
        else
        {
            ImGuiInterface::TextDisabled("No Dirty Files");
        }

        ImGuiInterface::Separator();

        dirtyList.clear();

    }

}

