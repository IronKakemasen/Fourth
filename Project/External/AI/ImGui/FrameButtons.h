
#pragma once

#include "../../../Engine/LowerLayer/DebugSystem/Runtime/ImGuiDebugger/ImGuiInclude.h"

//2026/12/13 AIに作成してもらったImGuiを用いたスタートストップボタンの描画
//https://chatgpt.com/share/6b1ebb30-c80c-83ee-8193-40d22eec2176

class FrameButtons
{
#ifndef NDEBUG

public:

    enum class State
    {
        Playing,
        Paused
    };

    void Render();

    bool IsPlaying() const;

    // Step要求を取得（一度取得するとfalseに戻る）
    bool ConsumeStepRequest();

    // Reset要求を取得（一度取得するとfalseに戻る）
    bool ConsumeResetRequest();

private:
    // 初期状態はPaused
    State state = State::Paused;

    bool stepRequested = false;
    bool resetRequested = false;

    bool Button(const char* id, int type, bool active);

#endif // !NDEBUG

};
