#include "CameraNodeEditor.h"


#ifndef NDEBUG


namespace
{
    constexpr const char* kDragPayloadType = "CAMERA_SOCKET";

    constexpr float kItemHeight = 20.0f;
    constexpr float kPinRadius = 5.5f;
    constexpr float kLineThickness = 2.0f;
    constexpr float kLineHitRadius = 8.0f;
    constexpr int kBezierSegments = 32;

    constexpr ImU32 kCameraPinColor =
        IM_COL32(101, 189, 244, 255);

    constexpr ImU32 kSocketPinColor =
        IM_COL32(99, 221, 187, 255);

    constexpr ImU32 kPinHoverColor =
        IM_COL32(255, 255, 255, 255);

    constexpr ImU32 kConnectionColor =
        IM_COL32(111, 190, 220, 230);

    constexpr ImU32 kPreviewColor =
        IM_COL32(130, 210, 255, 230);

    constexpr ImU32 kItemHoverColor =
        IM_COL32(255, 255, 255, 15);

    constexpr ImU32 kItemActiveColor =
        IM_COL32(45, 115, 155, 65);

    constexpr ImU32 kPanelBackground =
        IM_COL32(37, 45, 54, 255);

    constexpr ImU32 kPanelBorder =
        IM_COL32(77, 255, 107, 255);

    float DistanceSquared(const ImVec2& a, const ImVec2& b)
    {
        const float dx = a.x - b.x;
        const float dy = a.y - b.y;
        return dx * dx + dy * dy;
    }

    float DistanceToSegmentSquared(
        const ImVec2& point,
        const ImVec2& a,
        const ImVec2& b)
    {
        const ImVec2 ab(b.x - a.x, b.y - a.y);
        const ImVec2 ap(point.x - a.x, point.y - a.y);

        const float lengthSquared =
            ab.x * ab.x + ab.y * ab.y;

        if (lengthSquared <= 0.0001f)
        {
            return DistanceSquared(point, a);
        }

        const float t = std::clamp(
            (ap.x * ab.x + ap.y * ab.y) / lengthSquared,
            0.0f,
            1.0f);

        const ImVec2 closest(
            a.x + ab.x * t,
            a.y + ab.y * t);

        return DistanceSquared(point, closest);
    }

    ImVec2 GetBezierPoint(
        const ImVec2& start,
        const ImVec2& control1,
        const ImVec2& control2,
        const ImVec2& end,
        float t)
    {
        const float u = 1.0f - t;

        const float b0 = u * u * u;
        const float b1 = 3.0f * u * u * t;
        const float b2 = 3.0f * u * t * t;
        const float b3 = t * t * t;

        return ImVec2(
            b0 * start.x +
            b1 * control1.x +
            b2 * control2.x +
            b3 * end.x,

            b0 * start.y +
            b1 * control1.y +
            b2 * control2.y +
            b3 * end.y);
    }

    void DrawPin(
        ImDrawList* drawList,
        const ImVec2& position,
        ImU32 color,
        bool hovered)
    {
        if (hovered)
        {
            drawList->AddCircleFilled(
                position,
                kPinRadius + 2.5f,
                IM_COL32(255, 255, 255, 20));
        }

        drawList->AddCircleFilled(
            position,
            kPinRadius,
            color);

        drawList->AddCircle(
            position,
            kPinRadius,
            hovered ? kPinHoverColor : color,
            16,
            hovered ? 1.5f : 1.0f);
    }
}


void CameraNodeEditorAI::Draw(
    CameraMap& cameras,
    SocketMap& socketedCameraMap)
{
    cameraPinPositions_.clear();
    socketPinPositions_.clear();

    // ---- Style ----

    ImGui::PushStyleVar(
        ImGuiStyleVar_WindowPadding,
        ImVec2(14.0f, 12.0f));

    ImGui::PushStyleVar(
        ImGuiStyleVar_FramePadding,
        ImVec2(8.0f, 6.0f));

    ImGui::PushStyleVar(
        ImGuiStyleVar_ItemSpacing,
        ImVec2(8.0f, 8.0f));

    ImGui::PushStyleVar(
        ImGuiStyleVar_FrameRounding,
        5.0f);

    ImGui::PushStyleVar(
        ImGuiStyleVar_ChildRounding,
        7.0f);

    ImGui::PushStyleVar(
        ImGuiStyleVar_GrabRounding,
        5.0f);

    ImGui::PushStyleColor(
        ImGuiCol_ChildBg,
        ImVec4(0.055f, 0.070f, 0.090f, 1.0f));

    ImGui::PushStyleColor(
        ImGuiCol_Border,
        ImVec4(0.20f, 0.25f, 0.31f, 1.0f));

    ImGui::PushStyleColor(
        ImGuiCol_Text,
        ImVec4(0.88f, 0.92f, 0.96f, 1.0f));

    ImGui::PushStyleColor(
        ImGuiCol_HeaderHovered,
        ImVec4(0.28f, 0.38f, 0.48f, 0.45f));

    ImGui::PushStyleColor(
        ImGuiCol_HeaderActive,
        ImVec4(0.25f, 0.43f, 0.56f, 0.65f));

    // ---- Main panel ----

    ImGui::BeginChild(
        "CameraSocketEditorPanel",
        ImVec2(0.0f, 0.0f),
        true,
        ImGuiWindowFlags_NoScrollbar);

    if (ImGui::BeginTable(
        "CameraSocketEditorTable",
        2,
        ImGuiTableFlags_SizingStretchSame))
    {
        ImGui::TableSetupColumn("Cameras");
        ImGui::TableSetupColumn("Sockets");

        const float textHeight = ImGui::GetTextLineHeight();

        // ==========================================
        // Camera list
        // ==========================================

        ImGui::TableNextRow();
        ImGui::TableSetColumnIndex(0);

        for (auto& [cameraName, camera] : cameras)
        {
            if (!camera)
            {
                continue;
            }

            ImGui::PushID(cameraName.c_str());

            const ImVec2 itemMin = ImGui::GetCursorScreenPos();

            const float itemWidth =
                ImGui::GetContentRegionAvail().x;

            ImGui::InvisibleButton(
                "CameraItem",
                ImVec2(itemWidth, kItemHeight));

            const bool hovered = ImGui::IsItemHovered();
            const bool active = ImGui::IsItemActive();

            const ImVec2 itemMax(
                itemMin.x + itemWidth,
                itemMin.y + kItemHeight);

            ImDrawList* drawList = ImGui::GetWindowDrawList();

            // ---- Connection state ----

            bool connected = false;

            for (const auto& [tag, cameraPtr] : socketedCameraMap)
            {
                if (cameraPtr == camera.get())
                {
                    connected = true;
                    break;
                }
            }

            // ---- Always visible background ----

            drawList->AddRectFilled(
                itemMin,
                itemMax,
                IM_COL32(10, 20, 20, 255),
                5.0f);

            // ---- Always visible border ----

            drawList->AddRect(
                itemMin,
                itemMax,
                IM_COL32(75, 95, 115, 255),
                5.0f,
                0,
                1.0f);

            // ---- Connected highlight ----

            if (connected)
            {
                drawList->AddRectFilled(
                    itemMin,
                    itemMax,
                    IM_COL32(45, 115, 155, 65),
                    5.0f);
            }



            // ---- Hover / Active highlight ----

            if (hovered || active)
            {
                drawList->AddRectFilled(
                    itemMin,
                    itemMax,
                    active
                    ? kItemActiveColor
                    : kItemHoverColor,
                    5.0f);
            }

            // ---- Camera name ----

            const float textY =
                itemMin.y + (kItemHeight - textHeight) * 0.5f;

            drawList->AddText(
                ImVec2(itemMin.x + 8.0f, textY),
                ImGui::GetColorU32(ImGuiCol_Text),
                cameraName.c_str());

            // ---- Camera pin ----

            const ImVec2 pinPosition(
                itemMax.x - 12.0f,
                itemMin.y + kItemHeight * 0.5f);

            cameraPinPositions_[cameraName] = pinPosition;

            DrawPin(
                drawList,
                pinPosition,
                kCameraPinColor,
                hovered);

            // ---- Drag source ----

            if (ImGui::BeginDragDropSource(
                ImGuiDragDropFlags_SourceAllowNullID))
            {
                ImGui::SetDragDropPayload(
                    kDragPayloadType,
                    cameraName.c_str(),
                    cameraName.size() + 1);

                ImGui::TextUnformatted(cameraName.c_str());

                ImGui::EndDragDropSource();
            }

            ImGui::PopID();
        }

        // ==========================================
        // Socket list
        // ==========================================

        ImGui::TableSetColumnIndex(1);

        const int socketCount =
            static_cast<int>(SocketTag::kCount);

        for (int i = 0; i < socketCount; ++i)
        {
            const SocketTag tag =
                static_cast<SocketTag>(i);

            // 文字列をローカル変数に保持
            const std::string socketName =
                StructuredBufferCameraData::SocketName(tag);

            ImGui::PushID(i);

            const ImVec2 itemMin = ImGui::GetCursorScreenPos();

            const float itemWidth =
                ImGui::GetContentRegionAvail().x;

            ImGui::InvisibleButton(
                "SocketItem",
                ImVec2(itemWidth, kItemHeight));

            const bool hovered = ImGui::IsItemHovered();
            const bool active = ImGui::IsItemActive();

            const ImVec2 itemMax(
                itemMin.x + itemWidth,
                itemMin.y + kItemHeight);

            ImDrawList* drawList = ImGui::GetWindowDrawList();

            // ---- Always visible background ----

            drawList->AddRectFilled(
                itemMin,
                itemMax,
                IM_COL32(10,20,20, 255),
                5.0f);

            // ---- Always visible border ----

            drawList->AddRect(
                itemMin,
                itemMax,
                IM_COL32(75, 95, 115, 255),
                5.0f,
                0,
                1.0f);

            // ---- Hover / Active highlight ----

            if (socketedCameraMap.find(tag) != socketedCameraMap.end() &&
                socketedCameraMap.at(tag) != nullptr)
            {
                drawList->AddRectFilled(
                    itemMin,
                    itemMax,
                    IM_COL32(45, 115, 155, 100),
                    5.0f);
            }

            if (hovered || active)
            {
                drawList->AddRectFilled(
                    itemMin,
                    itemMax,
                    active
                    ? kItemActiveColor
                    : kItemHoverColor,
                    5.0f);
            }

            // ---- Socket pin ----

            const ImVec2 pinPosition(
                itemMin.x + 12.0f,
                itemMin.y + kItemHeight * 0.5f);

            socketPinPositions_[tag] = pinPosition;

            DrawPin(
                drawList,
                pinPosition,
                kSocketPinColor,
                hovered);

            // ---- Socket name ----

            const float textY =
                itemMin.y + (kItemHeight - textHeight) * 0.5f;

            drawList->AddText(
                ImVec2(itemMin.x + 28.0f, textY),
                ImGui::GetColorU32(ImGuiCol_Text),
                socketName.c_str());

            // ---- Drag & Drop target ----

            if (ImGui::BeginDragDropTarget())
            {
                if (const ImGuiPayload* payload =
                    ImGui::AcceptDragDropPayload(kDragPayloadType))
                {
                    const char* cameraName =
                        static_cast<const char*>(payload->Data);

                    auto cameraIt = cameras.find(cameraName);

                    if (cameraIt != cameras.end() &&
                        cameraIt->second)
                    {
                        // 既存接続は上書き
                        socketedCameraMap[tag] =
                            cameraIt->second.get();

                        Logger::ConsoleLog<Logger::kInfo>
                            ("Connected " + std::string(cameraName) + " -> " + StructuredBufferCameraData::SocketName(tag));
                    }
                }

                ImGui::EndDragDropTarget();
            }

            ImGui::PopID();
        }

        ImGui::EndTable();
    }

    // ---- Connections ----

    DrawConnections(cameras, socketedCameraMap);

    ImGui::EndChild();

    // ---- Restore style ----

    ImGui::PopStyleColor(5);
    ImGui::PopStyleVar(6);
}

void CameraNodeEditorAI::DrawConnections(
    const CameraMap& cameras,
    SocketMap& socketedCameraMap)
{
    // Foreground draw list を使ってクリッピングを避ける
    ImDrawList* drawList = ImGui::GetForegroundDrawList();

    // ---- Existing connections ----

    for (auto it = socketedCameraMap.begin();
        it != socketedCameraMap.end();)
    {
        const SocketTag socketTag = it->first;
        CameraBehavior* connectedCamera = it->second;

        if (!connectedCamera)
        {
            it = socketedCameraMap.erase(it);
            continue;
        }

        // CameraBehavior* からカメラ名を逆引き
        std::string cameraName;

        for (const auto& [name, camera] : cameras)
        {
            if (camera && camera.get() == connectedCamera)
            {
                cameraName = name;
                break;
            }
        }

        if (cameraName.empty())
        {
            ++it;
            continue;
        }

        auto cameraPosIt =
            cameraPinPositions_.find(cameraName);

        auto socketPosIt =
            socketPinPositions_.find(socketTag);

        if (cameraPosIt == cameraPinPositions_.end() ||
            socketPosIt == socketPinPositions_.end())
        {
            ++it;
            continue;
        }

        const ImVec2 start = cameraPosIt->second;
        const ImVec2 end = socketPosIt->second;

        DrawBezier(
            drawList,
            start,
            end,
            kConnectionColor,
            kLineThickness);

        // 接続線クリックで切断
        if (ImGui::IsMouseClicked(ImGuiMouseButton_Left) &&
            !ImGui::IsMouseDragging(ImGuiMouseButton_Left) &&
            IsMouseOnBezier(
                start,
                end,
                ImGui::GetIO().MousePos,
                kLineHitRadius))
        {
            it = socketedCameraMap.erase(it);
            continue;
        }

        ++it;
    }

    // ---- Drag preview ----

    const ImGuiPayload* payload =
        ImGui::GetDragDropPayload();

    if (!payload ||
        !payload->IsDataType(kDragPayloadType))
    {
        return;
    }

    const char* cameraName =
        static_cast<const char*>(payload->Data);

    auto cameraPosIt =
        cameraPinPositions_.find(cameraName);

    if (cameraPosIt == cameraPinPositions_.end())
    {
        return;
    }

    DrawBezier(
        drawList,
        cameraPosIt->second,
        ImGui::GetIO().MousePos,
        kPreviewColor,
        kLineThickness);
}

void CameraNodeEditorAI::DrawBezier(
    ImDrawList* drawList,
    const ImVec2& start,
    const ImVec2& end,
    ImU32 color,
    float thickness) const
{
    const float controlOffset =
        Comparison::Max(40.0f, std::abs(end.x - start.x) * 0.5f);

    const ImVec2 control1(
        start.x + controlOffset,
        start.y);

    const ImVec2 control2(
        end.x - controlOffset,
        end.y);

    ImVec2 previous = start;

    for (int i = 1; i <= kBezierSegments; ++i)
    {
        const float t =
            static_cast<float>(i) /
            static_cast<float>(kBezierSegments);

        const ImVec2 current = GetBezierPoint(
            start,
            control1,
            control2,
            end,
            t);

        drawList->AddLine(
            previous,
            current,
            color,
            thickness);

        previous = current;
    }
}

bool CameraNodeEditorAI::IsMouseOnBezier(
    const ImVec2& start,
    const ImVec2& end,
    const ImVec2& mousePos,
    float hitRadius) const
{
    const float controlOffset =
        Comparison::Max(40.0f, std::abs(end.x - start.x) * 0.5f);

    const ImVec2 control1(
        start.x + controlOffset,
        start.y);

    const ImVec2 control2(
        end.x - controlOffset,
        end.y);

    ImVec2 previous = start;

    const float hitRadiusSquared =
        hitRadius * hitRadius;

    for (int i = 1; i <= kBezierSegments; ++i)
    {
        const float t =
            static_cast<float>(i) /
            static_cast<float>(kBezierSegments);

        const ImVec2 current = GetBezierPoint(
            start,
            control1,
            control2,
            end,
            t);

        if (DistanceToSegmentSquared(
            mousePos,
            previous,
            current) <= hitRadiusSquared)
        {
            return true;
        }

        previous = current;
    }

    return false;
}
#endif // !NDEBUG
