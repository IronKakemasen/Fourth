#pragma once

#ifndef NDEBUG

#include "../../../Assets/Shared/StructuredBufferCameraData.h"
#include "../../../Engine/LowerLayer/DebugSystem/Runtime/ImGuiDebugger/ImGuiInclude.h"

#endif // !NDEBUG






//12/06チャットGPTに作成してもらった、ImGuiによるノードエディタ
//https://chatgpt.com/share/6b148799-5d30-83ec-8db5-476db38fab65


class CameraBehavior;
    
class CameraNodeEditorAI
{
#ifndef NDEBUG


public:
    using SocketTag = StructuredBufferCameraData::SocketTag;

    using CameraMap =
        std::unordered_map<std::string, std::unique_ptr<CameraBehavior>>;

    using SocketMap =
        std::unordered_map<SocketTag, CameraBehavior*>;

    void Draw(CameraMap& cameras, SocketMap& socketedCameraMap);

private:
    void DrawConnections(
        const CameraMap& cameras,
        SocketMap& socketedCameraMap);

    void DrawBezier(
        ImDrawList* drawList,
        const ImVec2& start,
        const ImVec2& end,
        ImU32 color,
        float thickness) const;

    bool IsMouseOnBezier(
        const ImVec2& start,
        const ImVec2& end,
        const ImVec2& mousePos,
        float hitRadius) const;

private:

    std::unordered_map<std::string, ImVec2> cameraPinPositions_;
    std::unordered_map<SocketTag, ImVec2> socketPinPositions_;

#endif // !NDEBUG

};