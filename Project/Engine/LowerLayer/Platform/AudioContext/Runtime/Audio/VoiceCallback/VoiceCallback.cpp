#include "PreCompileHeader.h"
#include "VoiceCallBack.h"


void STDMETHODCALLTYPE AudioContext::Audio::VoiceCallback::OnBufferEnd(void*)
{
    isFinished.store(true, std::memory_order_release);
}

bool AudioContext::Audio::VoiceCallback::IsFinished()const
{
    return isFinished;
}
 