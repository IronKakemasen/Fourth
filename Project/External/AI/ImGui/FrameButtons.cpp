
#include "FrameButtons.h"

#ifndef NDEBUG

bool FrameButtons::Button(const char* id, int type, bool active)
{
    const float scale = 0.75f;

    ImVec2 size(38.0f * scale, 32.0f * scale);

    ImGui::InvisibleButton(id, size);

    bool hovered = ImGui::IsItemHovered();
    bool held = ImGui::IsItemActive();
    bool clicked = ImGui::IsItemClicked();

    
    bool pressed = held;

    ImDrawList* draw = ImGui::GetWindowDrawList();

    ImVec2 p = ImGui::GetItemRectMin();
    ImVec2 q = ImGui::GetItemRectMax();

    // 背景色
    ImU32 bgColor;

    if (pressed)
        bgColor = IM_COL32(165, 165, 165, 255);
    else if (active)
        bgColor = IM_COL32(192, 192, 192, 255);
    else if (hovered)
        bgColor = IM_COL32(180, 180, 180, 255);
    else
        bgColor = IM_COL32(150, 150, 150, 255);

    draw->AddRectFilled(p, q, bgColor);

    // ボタンの立体枠
    ImU32 light = IM_COL32(255, 255, 255, 255);
    ImU32 dark = IM_COL32(30, 30, 30, 255);
    ImU32 mid = IM_COL32(100, 100, 100, 255);

    if (pressed)
    {
        // 凹んだ状態：上・左を暗く、下・右を明るく
        draw->AddLine(
            ImVec2(p.x, q.y),
            ImVec2(p.x, p.y),
            dark
        );

        draw->AddLine(
            ImVec2(p.x, p.y),
            ImVec2(q.x, p.y),
            dark
        );

        draw->AddLine(
            ImVec2(q.x, p.y),
            ImVec2(q.x, q.y),
            light
        );

        draw->AddLine(
            ImVec2(q.x, q.y),
            ImVec2(p.x, q.y),
            light
        );
    }
    else
    {
        // 通常状態：上・左を明るく、下・右を暗く
        draw->AddLine(
            ImVec2(p.x, q.y),
            ImVec2(p.x, p.y),
            light
        );

        draw->AddLine(
            ImVec2(p.x, p.y),
            ImVec2(q.x, p.y),
            light
        );

        draw->AddLine(
            ImVec2(q.x, p.y),
            ImVec2(q.x, q.y),
            dark
        );

        draw->AddLine(
            ImVec2(q.x, q.y),
            ImVec2(p.x, q.y),
            dark
        );
    }

    // アイコンの位置
    float cx = (p.x + q.x) * 0.5f;
    float cy = (p.y + q.y) * 0.5f;

    // 押している間は1px下・右にずらす
    if (pressed)
    {
        cx += 1.0f;
        cy += 1.0f;
    }

    // アイコン色
    ImU32 iconColor;

    if (type == 0)
    {
        // Play
        iconColor = IM_COL32(38, 140, 115, 255);
    }
    else if (type == 1)
    {
        // Pause
        iconColor = IM_COL32(255, 64, 38, 255);
    }
    else
    {
        // Step
        iconColor = IM_COL32(30, 30, 30, 255);
    }

    // アイコン描画
    if (type == 0)
    {
        // Play（三角形）
        float w = 8.0f * scale;
        float h = 10.0f * scale;

        draw->AddTriangleFilled(
            ImVec2(cx - w * 0.5f, cy - h),
            ImVec2(cx - w * 0.5f, cy + h),
            ImVec2(cx + w, cy),
            iconColor
        );
    }
    else if (type == 1)
    {
        // Pause（二本線）
        float w = 4.0f * scale;
        float h = 11.0f * scale;
        float gap = 3.0f * scale;

        draw->AddRectFilled(
            ImVec2(cx - gap - w, cy - h),
            ImVec2(cx - gap, cy + h),
            iconColor
        );

        draw->AddRectFilled(
            ImVec2(cx + gap, cy - h),
            ImVec2(cx + gap + w, cy + h),
            iconColor
        );
    }
    else
    {
        // Step（右向き矢印）
        float w = 8.0f * scale;
        float h = 9.0f * scale;

        draw->AddTriangleFilled(
            ImVec2(cx - w, cy - h),
            ImVec2(cx - w, cy + h),
            ImVec2(cx + w, cy),
            iconColor
        );

        // 矢印の終端
        draw->AddRectFilled(
            ImVec2(cx + w, cy - h),
            ImVec2(cx + w + 2.0f * scale, cy + h),
            iconColor
        );
    }

    return clicked;
}

void FrameButtons::Render()
{
    ImGuiIO& io = ImGui::GetIO();

    ImGui::SetNextWindowPos
    (
        ImVec2(io.DisplaySize.x * 0.5f, 10.0f),
        ImGuiCond_FirstUseEver,
        ImVec2(0.5f, 0.0f)
    );

    //ImGui::SetNextWindowFocus();

    ImGui::Begin(
        "##FrameButtons",
        nullptr,
        ImGuiWindowFlags_NoTitleBar |
        ImGuiWindowFlags_NoResize |
        ImGuiWindowFlags_NoScrollbar |
        ImGuiWindowFlags_AlwaysAutoResize
    );

    ImGui::BringWindowToDisplayFront(ImGui::GetCurrentWindow());

    ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, ImVec2(2.0f * 0.75f, 0.0f));

    // Play
    if (Button("##Play", 0, state == State::Playing))
    {
        state = State::Playing;
        stepRequested = false;
    }

    ImGui::SameLine();

    // Pause
    if (Button("##Pause", 1, state == State::Paused))
    {
        state = State::Paused;
    }

    // Pause中だけStepを表示
    if (state == State::Paused)
    {
        ImGui::SameLine();

        if (Button("##Step", 2, false))
        {
            stepRequested = true;
        }
    }

    ImGui::PopStyleVar();

    ImGui::End();
}

bool FrameButtons::ConsumeStepRequest()
{
    bool requested = stepRequested;
    stepRequested = false;

    return requested;
}

#endif