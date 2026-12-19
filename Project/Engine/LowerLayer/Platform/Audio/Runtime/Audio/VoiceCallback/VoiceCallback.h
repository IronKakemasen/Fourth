#pragma once
#include "../Audio.h"
#include <xaudio2.h>



class AudioContext::Audio::VoiceCallback: public IXAudio2VoiceCallback
{
public:

    bool IsFinished()const;
    void ResetFlag();

private:

    //再生の終了を知らせる
    virtual void STDMETHODCALLTYPE OnBufferEnd(void*) override;

    virtual void STDMETHODCALLTYPE OnVoiceProcessingPassStart(UINT32) override {}
    virtual void STDMETHODCALLTYPE OnVoiceProcessingPassEnd() override {}
    virtual void STDMETHODCALLTYPE OnStreamEnd() override {}
    virtual void STDMETHODCALLTYPE OnBufferStart(void*) override {}
    virtual void STDMETHODCALLTYPE OnLoopEnd(void*) override {}
    virtual void STDMETHODCALLTYPE OnVoiceError(void*, HRESULT) override {}

    std::atomic_bool isFinished = false;
};