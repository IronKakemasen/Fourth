#include "SoundDebugger.h"



//外部
#include "../../../../../DebugSystem/Runtime/ImGuiDebugger/WorkspaceWindow/WorkspaceWindow.h"
#include "../../../../../DebugSystem/DebugContextDiplomats.h"


SoundType::Tag AudioContext::Audio::SoundDebugger::WorkspaceWindow::ExpandToolsInWindow
(
	Sounds& sounds_,
	DebugContextDiplomat& debugContextDiplomat_
)
{
	ImGuiInterface::Window workspaceWindow
	(
		DebugContext::ImGuiDebugger::WorkspaceWindow::kWindowName,
		DebugContext::ImGuiDebugger::WorkspaceWindow::kWindowAttach
	);

	if (ImGuiInterface::BeginTabBarBool(DebugContext::ImGuiDebugger::WorkspaceWindow::kTabBarName))
	{
		if (ImGuiInterface::BeginTabItemBool("Sound"))
		{
			//サウンドファイルの一覧を表示する(選択できる)
			ShowSelectableFiles(sounds_,debugContextDiplomat_);


			ImGuiInterface::EndTabItem();
		}

		ImGuiInterface::EndTabBar();
	}

    return focusedSound.has_value() ? focusedSound->first : SoundType::Tag::kCount;
}

void AudioContext::Audio::SoundDebugger::WorkspaceWindow::NotifyFocusedName
(
	DebugContextDiplomat& debugContextDiplomat_,
	std::string const& name_
)
{
	//デバッグエージェントでワークスペースウィンドウに選択しているサウンド名を知らせる
	auto& debugAgent = debugContextDiplomat_.Access<DebugContext::ExecutionAgent>();

	debugAgent.FocusInWorkspaceWindow<SoundDataAI>(name_);
}

void AudioContext::Audio::SoundDebugger::WorkspaceWindow::ShowSelectableFiles
(
    Sounds const& sounds_,
    DebugContextDiplomat& debugContextDiplomat_
)
{
    constexpr Vector4<UINT> textColor = { 230, 230, 230, 255 };

    auto const available = ImGuiInterface::GetContentRegionAvail();
    auto const columnCount = available.x < kTileRect.x ? 1U : UINT(available.x / kTileRect.x);

    for (UINT i = 0; i < UINT(SoundType::Tag::kCount); ++i)
    {
        auto soundType = SoundType::Tag(i);
        auto const& soundMap = sounds_.at(i);

        std::string typeName = "< " + SoundType::SoundTagName(soundType) + " >";

        ImGuiInterface::TextColored
        (
            ImGuiInterface::Color<ImGuiInterface::kGreen>(),
            typeName.c_str()
        );

        ImGuiInterface::BeginColumns
        (
            SoundType::SoundTagName(soundType).c_str(),
            int(columnCount),
            false
        );

        for (auto const& [soundName, playbacker] : soundMap)
        {
            const bool isSelected =
            focusedSound.has_value()         &&
            focusedSound->first == soundType &&
            focusedSound->second == soundName;

            //表示されるアイコンの左上座標
            auto const itemLT = ImGuiInterface::GetCursorScreenPos() + kItemLTAdjustment;

            //サウンドのラベル名
            std::string soundLabel = SoundType::SoundTagName(soundType) + "##" + soundName;

            //当たり判定の矩形
            if (ImGuiInterface::InvisibleButton(soundLabel.c_str(),kTileRect))
            {
                focusedSound = std::make_pair(soundType, soundName);
                NotifyFocusedName(debugContextDiplomat_, soundName);
            }

            //タイルの描画
            RenderTile(itemLT, isSelected);

            //音符アイコン？を描画
            RenderMusicNote(itemLT, soundType);

            //サウンド名
            ImGuiInterface::AddText
            (
                itemLT + kSoundNameOffset,
                soundName.c_str(),
                textColor
            );

            ImGuiInterface::NextColumn();
        }

        ImGuiInterface::EndColumns();

        if (i == 0)
        {
            ImGuiInterface::Spacing();
            ImGuiInterface::Separator();
        }
    }
}

void AudioContext::Audio::SoundDebugger::WorkspaceWindow::RenderTile(Vector2 const& itemLT_, bool isSelected_)const
{
    ImGuiInterface::AddRectFilled
    (
        itemLT_,
        itemLT_ + kTileRect,
        kTileColor[isSelected_]
    );
}

void AudioContext::Audio::SoundDebugger::WorkspaceWindow::RenderMusicNote
(
    Vector2 const& itemLT_,
    SoundType::Tag tag_
)const
{
    float x = itemLT_.x + kIconCenterOffset.x;
    float y = itemLT_.y + kIconCenterOffset.y;
    UINT i = (UINT)tag_;

    //音符の棒
    ImGuiInterface::AddRectFilled
    (
        Vector2(x + 7.0f, y - 29.0f),
        Vector2(x + 12.0f, y + 2.0f),
        kMusicNoteColors[i]
    );

    //音符の旗
    ImGuiInterface::AddTriangleFilled
    (
        Vector2(x + 9.0f, y - 30.0f),
        Vector2(x + 28.0f, y - 24.0f),
        Vector2(x + 27.0f, y - 10.0f),
        kMusicNoteColors[i]
    );

    ImGuiInterface::AddTriangleFilled
    (
        Vector2(x + 10.0f, y - 30.0f),
        Vector2(x + 27.0f, y - 10.0f),
        Vector2(x + 18.0f, y - 15.0f),
        kMusicNoteColors[i]
    );

    //音符の腹
    ImGuiInterface::AddTriangleFilled
    (
        Vector2(x, y),
        Vector2(x - 13.0f, y - 5.0f),
        Vector2(x - 9.0f, y - 12.0f),
        kMusicNoteColors[i]
    );

    ImGuiInterface::AddTriangleFilled
    (
        Vector2(x, y),
        Vector2(x - 9.0f, y - 12.0f),
        Vector2(x, y - 14.0f),
        kMusicNoteColors[i]
    );

    ImGuiInterface::AddTriangleFilled
    (
        Vector2(x, y),
        Vector2(x, y - 14.0f),
        Vector2(x + 9.0f, y - 10.0f),
        kMusicNoteColors[i]
    );

    ImGuiInterface::AddTriangleFilled
    (
        Vector2(x, y),
        Vector2(x + 9.0f, y - 10.0f),
        Vector2(x + 12.0f, y - 3.0f),
        kMusicNoteColors[i]
    );

    ImGuiInterface::AddTriangleFilled
    (
        Vector2(x, y),
        Vector2(x + 12.0f, y - 3.0f),
        Vector2(x + 8.0f, y + 5.0f),
        kMusicNoteColors[i]
    );

    ImGuiInterface::AddTriangleFilled
    (
        Vector2(x, y),
        Vector2(x + 8.0f, y + 5.0f),
        Vector2(x - 1.0f, y + 7.0f),
        kMusicNoteColors[i]
    );

    ImGuiInterface::AddTriangleFilled
    (
        Vector2(x, y),
        Vector2(x - 1.0f, y + 7.0f),
        Vector2(x - 11.0f, y + 3.0f),
        kMusicNoteColors[i]
    );

    ImGuiInterface::AddTriangleFilled
    (
        Vector2(x, y),
        Vector2(x - 11.0f, y + 3.0f),
        Vector2(x - 13.0f, y - 5.0f),
        kMusicNoteColors[i]
    );

}


