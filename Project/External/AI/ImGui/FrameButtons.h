
#pragma once

#ifndef NDEBUG
#include "../../../Engine/LowerLayer/DebugSystem/Runtime/ImGuiDebugger/ImGuiInclude.h"
#endif

class FrameButtons
{
#ifndef NDEBUG

public:
    enum class State
    {
        Stopped,
        Playing,
        Paused
    };

    void Render();

    State GetState() const { return state; }
    bool IsPlaying() const { return state == State::Playing; }
    bool IsPaused() const { return state == State::Paused; }
    bool IsStopped() const { return state == State::Stopped; }

    // Stepボタンが押されたか取得する（一度取得するとfalseに戻る）
    bool ConsumeStepRequest();

private:
    State state = State::Stopped;
    bool stepRequested = false;

    bool Button(const char* id, int type, bool active);

#endif
};
