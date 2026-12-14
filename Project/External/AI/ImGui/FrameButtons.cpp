
#include "PreCompileHeader.h"
#include "FrameButtons.h"


bool FrameButtons::Button(const char* id, int type, bool active)
{

#ifndef NDEBUG\

    const float scale = 0.75f;

    ImVec2 size(38.0f * scale, 32.0f * scale);
    ImVec2 pos = ImGui::GetCursorScreenPos();

    bool clicked = ImGui::InvisibleButton(id, size);

    bool hovered = ImGui::IsItemHovered();
    bool pressed = ImGui::IsItemActive();

    ImDrawList* draw = ImGui::GetWindowDrawList();

    // ボタン背景色
    ImU32 bg;

    if (pressed)
        bg = IM_COL32(165, 165, 165, 255);
    else if (active)
        bg = IM_COL32(100, 100, 100, 255);
    else if (hovered)
        bg = IM_COL32(205, 205, 205, 255);
    else
        bg = IM_COL32(192, 192, 192, 255);

    ImU32 light = IM_COL32(255, 255, 255, 255);
    ImU32 dark = IM_COL32(125, 125, 255, 255);

    // 背景描画
    draw->AddRectFilled(
        pos,
        ImVec2(pos.x + size.x, pos.y + size.y),
        bg
    );

    // 立体枠
    if (pressed || active)
    {
        // 凹んだ状態
        draw->AddLine(
            pos,
            ImVec2(pos.x + size.x, pos.y),
            dark
        );

        draw->AddLine(
            pos,
            ImVec2(pos.x, pos.y + size.y),
            dark
        );

        draw->AddLine(
            ImVec2(pos.x, pos.y + size.y),
            ImVec2(pos.x + size.x, pos.y + size.y),
            light
        );

        draw->AddLine(
            ImVec2(pos.x + size.x, pos.y),
            ImVec2(pos.x + size.x, pos.y + size.y),
            light
        );
    }
    else
    {
        // 通常状態
        draw->AddLine(
            pos,
            ImVec2(pos.x + size.x - 1, pos.y),
            light
        );

        draw->AddLine(
            pos,
            ImVec2(pos.x, pos.y + size.y - 1),
            light
        );

        draw->AddLine(
            ImVec2(pos.x, pos.y + size.y - 1),
            ImVec2(pos.x + size.x, pos.y + size.y - 1),
            dark
        );

        draw->AddLine(
            ImVec2(pos.x + size.x - 1, pos.y),
            ImVec2(pos.x + size.x - 1, pos.y + size.y),
            dark
        );
    }

    // アイコン中心
    ImVec2 c(
        pos.x + size.x * 0.5f,
        pos.y + size.y * 0.5f
    );

    // 押している間は少し右下にずらす
    if (pressed)
    {
        c.x += 1.0f;
        c.y += 1.0f;
    }

    // アイコン色
    ImU32 icon;

    if (type == 0)
    {
        // Play
        icon = ImGui::ColorConvertFloat4ToU32(
            ImVec4(0.15f, 0.55f, 0.45f, 1.0f)
        );
    }
    else if (type == 1)
    {
        // Pause
        icon = ImGui::ColorConvertFloat4ToU32(
            ImVec4(1.0f, 0.175f, 0.15f, 1.0f)
        );
    }
    else
    {
        // Step / Reset
        icon = IM_COL32(30, 30, 30, 255);
    }

    // -------------------------
    // Play
    // -------------------------
    if (type == 0)
    {
        draw->AddTriangleFilled(
            ImVec2(c.x - 6.0f * scale, c.y - 9.0f * scale),
            ImVec2(c.x - 6.0f * scale, c.y + 9.0f * scale),
            ImVec2(c.x + 9.0f * scale, c.y),
            icon
        );
    }

    // -------------------------
    // Pause
    // -------------------------
    else if (type == 1)
    {
        draw->AddRectFilled(
            ImVec2(c.x - 7.0f * scale, c.y - 9.0f * scale),
            ImVec2(c.x - 2.0f * scale, c.y + 9.0f * scale),
            icon
        );

        draw->AddRectFilled(
            ImVec2(c.x + 2.0f * scale, c.y - 9.0f * scale),
            ImVec2(c.x + 7.0f * scale, c.y + 9.0f * scale),
            icon
        );
    }

    // -------------------------
    // Step
    // -------------------------
    else if (type == 2)
    {
        float w = 8.0f * scale;
        float h = 9.0f * scale;

        draw->AddTriangleFilled(
            ImVec2(c.x - w, c.y - h),
            ImVec2(c.x - w, c.y + h),
            ImVec2(c.x + w, c.y),
            icon
        );

        draw->AddRectFilled(
            ImVec2(c.x + w, c.y - h),
            ImVec2(c.x + w + 2.0f * scale, c.y + h),
            icon
        );
    }

    // -------------------------
    // Reset
    // -------------------------
    else if (type == 3)
    {
        float s = scale;
        float thickness = 3.0f * s;

        icon = IM_COL32(0, 120, 130, 225); // Reset：青

        // 四角いループ部分
        draw->AddLine(
            ImVec2(c.x + 6.0f * s, c.y - 3.0f * s),
            ImVec2(c.x + 6.0f * s, c.y + 6.0f * s),
            icon,
            thickness
        );

        draw->AddLine(
            ImVec2(c.x + 6.0f * s, c.y + 6.0f * s),
            ImVec2(c.x - 6.0f * s, c.y + 6.0f * s),
            icon,
            thickness
        );

        draw->AddLine(
            ImVec2(c.x - 6.0f * s, c.y + 6.0f * s),
            ImVec2(c.x - 6.0f * s, c.y - 3.0f * s),
            icon,
            thickness
        );

        draw->AddLine(
            ImVec2(c.x - 6.0f * s, c.y - 3.0f * s),
            ImVec2(c.x + 4.0f * s, c.y - 3.0f * s),
            icon,
            thickness
        );

        // 矢印の先端
        draw->AddTriangleFilled(
            ImVec2(c.x - 6.0f * s, c.y - 10.0f * s),
            ImVec2(c.x - 12.0f * s, c.y - 3.0f * s),
            ImVec2(c.x, c.y - 3.0f * s),
            icon
        );
    }

    return clicked;

#else

return false;

#endif

}


void FrameButtons::Render()
{
#ifndef NDEBUG

    ImGui::SameLine();

    // ImGui内で最前面に表示
    ImGui::BringWindowToDisplayFront(
        ImGui::GetCurrentWindow()
    );

    ImGui::PushStyleVar(
        ImGuiStyleVar_ItemSpacing,
        ImVec2(2.0f * 0.75f, 0.0f)
    );

    // -------------------------
    // Play
    // -------------------------
    if (Button("##Play", 0, state == State::Playing))
    {
        if (state != State::Playing) Logger::ConsoleLog<Logger::kSystemLike>("Start");

        state = State::Playing;
        stepRequested = false;
    }

    ImGui::SameLine();

    // -------------------------
    // Pause
    // -------------------------
    if (Button("##Pause", 1, state == State::Paused))
    {
        if(state != State::Paused) Logger::ConsoleLog<Logger::kSystemLike>("Paused");

        state = State::Paused;
    }

    // -------------------------
    // Step（Paused中のみ）
    // -------------------------
    if (state == State::Paused)
    {
        ImGui::SameLine();

        if (Button("##Step", 2, false))
        {
            stepRequested = true;
            Logger::ConsoleLog<Logger::kSystemLike>("1 Frame Stepped");
        }
    }

    // -------------------------
    // Reset（常に一番右）
    // -------------------------
    ImGui::SameLine();

    if (Button("##Reset", 3, false))
    {
        state = State::Paused;

        stepRequested = false;
        resetRequested = true;

        Logger::ConsoleLog<Logger::kSystemLike>("Scene Reset");

    }

    ImGui::PopStyleVar();

#endif

}


bool FrameButtons::IsPlaying() const
{
    return state == State::Playing;
}


// Step要求取得
bool FrameButtons::ConsumeStepRequest()
{
    bool requested = stepRequested;
    stepRequested = false;

    return requested;
}


// Reset要求取得
bool FrameButtons::ConsumeResetRequest()
{
    bool requested = resetRequested;
    resetRequested = false;

    return requested;
}

