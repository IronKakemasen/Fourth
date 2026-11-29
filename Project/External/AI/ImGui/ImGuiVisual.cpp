#include "ImGuiVisual.h"
#include "../../../Engine/LowerLayer/DebugSystem/ImGuiDebugger/ImGuiInclude.h"




void ImGuiVisualAI::ApplyModernStyle()
{
#ifndef NDEBUG

    ImGuiStyle& style = ImGui::GetStyle();

    // =========================
    // Rounding
    // =========================
    style.WindowRounding = 7.0f;
    style.ChildRounding = 6.0f;
    style.FrameRounding = 5.0f;
    style.PopupRounding = 6.0f;
    style.ScrollbarRounding = 8.0f;
    style.GrabRounding = 5.0f;
    style.TabRounding = 5.0f;

    // =========================
    // Border
    // =========================
    style.WindowBorderSize = 1.5f;
    style.ChildBorderSize = 1.0f;
    style.FrameBorderSize = 0.0f;

    // =========================
    // Spacing
    // =========================
    style.WindowPadding = ImVec2(12, 12);
    style.FramePadding = ImVec2(9, 7);
    style.ItemSpacing = ImVec2(8, 8);
    style.ItemInnerSpacing = ImVec2(6, 5);

    // =========================
    // Scrollbar
    // =========================
    style.ScrollbarSize = 10.0f;

    ImVec4* c = style.Colors;

    // =========================
    // Text
    // =========================
    c[ImGuiCol_Text] =
        ImVec4(0.88f, 0.91f, 0.96f, 1.00f);

    c[ImGuiCol_TextDisabled] =
        ImVec4(0.38f, 0.43f, 0.51f, 1.00f);

    // =========================
    // Background
    // =========================
    c[ImGuiCol_WindowBg] =
        ImVec4(0.025f, 0.035f, 0.055f, 1.00f);

    c[ImGuiCol_ChildBg] =
        ImVec4(0.055f, 0.070f, 0.095f, 1.00f);

    c[ImGuiCol_PopupBg] =
        ImVec4(0.045f, 0.060f, 0.085f, 0.98f);

    // =========================
    // Border
    // =========================
    c[ImGuiCol_Border] =
        ImVec4(0.22f, 0.27f, 0.34f, 1.00f);

    c[ImGuiCol_BorderShadow] =
        ImVec4(0.00f, 0.00f, 0.00f, 0.45f);

    // =========================
    // Frame
    // =========================
    c[ImGuiCol_FrameBg] =
        ImVec4(0.075f, 0.095f, 0.125f, 1.00f);

    c[ImGuiCol_FrameBgHovered] =
        ImVec4(0.11f, 0.15f, 0.20f, 1.00f);

    c[ImGuiCol_FrameBgActive] =
        ImVec4(0.14f, 0.19f, 0.26f, 1.00f);

    // =========================
    // Title Bar
    // =========================
    c[ImGuiCol_TitleBg] =
        ImVec4(0.075f, 0.095f, 0.135f, 1.00f);

    c[ImGuiCol_TitleBgActive] =
        ImVec4(0.09f, 0.24f, 0.17f, 1.00f);

    c[ImGuiCol_TitleBgCollapsed] =
        ImVec4(0.045f, 0.060f, 0.085f, 1.00f);

    // =========================
    // Blue Accent
    // =========================
    c[ImGuiCol_CheckMark] =
        ImVec4(0.35f, 0.58f, 0.90f, 1.00f);

    c[ImGuiCol_SliderGrab] =
        ImVec4(0.23f, 0.42f, 0.68f, 1.00f);

    c[ImGuiCol_SliderGrabActive] =
        ImVec4(0.35f, 0.58f, 0.90f, 1.00f);

    // =========================
    // Buttons
    // =========================
    c[ImGuiCol_Button] =
        ImVec4(0.075f, 0.15f, 0.25f, 1.00f);

    c[ImGuiCol_ButtonHovered] =
        ImVec4(0.11f, 0.23f, 0.37f, 1.00f);

    c[ImGuiCol_ButtonActive] =
        ImVec4(0.14f, 0.28f, 0.44f, 1.00f);

    // =========================
    // Selection / Header
    // =========================
    c[ImGuiCol_Header] =
        ImVec4(0.075f, 0.18f, 0.14f, 1.00f);

    c[ImGuiCol_HeaderHovered] =
        ImVec4(0.10f, 0.27f, 0.19f, 1.00f);

    c[ImGuiCol_HeaderActive] =
        ImVec4(0.12f, 0.32f, 0.22f, 1.00f);

    // =========================
    // Separator
    // =========================
    c[ImGuiCol_Separator] =
        ImVec4(0.17f, 0.21f, 0.28f, 1.00f);

    c[ImGuiCol_SeparatorHovered] =
        ImVec4(0.25f, 0.42f, 0.60f, 1.00f);

    c[ImGuiCol_SeparatorActive] =
        ImVec4(0.32f, 0.54f, 0.82f, 1.00f);

    // =========================
    // Scrollbar
    // =========================
    c[ImGuiCol_ScrollbarBg] =
        ImVec4(0.025f, 0.035f, 0.050f, 1.00f);

    c[ImGuiCol_ScrollbarGrab] =
        ImVec4(0.16f, 0.20f, 0.27f, 1.00f);

    c[ImGuiCol_ScrollbarGrabHovered] =
        ImVec4(0.24f, 0.30f, 0.39f, 1.00f);

    c[ImGuiCol_ScrollbarGrabActive] =
        ImVec4(0.30f, 0.45f, 0.65f, 1.00f);

    // =========================
    // Tabs
    // =========================
    c[ImGuiCol_Tab] =
        ImVec4(0.055f, 0.075f, 0.105f, 1.00f);

    c[ImGuiCol_TabHovered] =
        ImVec4(0.10f, 0.25f, 0.18f, 1.00f);

    c[ImGuiCol_TabSelected] =
        ImVec4(0.075f, 0.20f, 0.145f, 1.00f);

    // =========================
    // Resize Grip
    // =========================
    c[ImGuiCol_ResizeGrip] =
        ImVec4(0.10f, 0.23f, 0.17f, 0.35f);

    c[ImGuiCol_ResizeGripHovered] =
        ImVec4(0.14f, 0.35f, 0.24f, 0.75f);

    c[ImGuiCol_ResizeGripActive] =
        ImVec4(0.18f, 0.45f, 0.30f, 1.00f);

#endif // !NDEBUG
}
