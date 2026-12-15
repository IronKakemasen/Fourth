#include "PreCompileHeader.h"
#include "VoiceCallback.h"


void STDMETHODCALLTYPE AudioContext::Audio::VoiceCallback::OnBufferEnd(void*)
{
    isFinished.store(true, std::memory_order_release);
}

bool AudioContext::Audio::VoiceCallback::IsFinished()const
{
    return isFinished;
}
 
void AudioContext::Audio::VoiceCallback::ResetFlag()
{
    isFinished = false;
}
