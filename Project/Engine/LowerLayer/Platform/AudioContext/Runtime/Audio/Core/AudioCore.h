#pragma once
#include "../Audio.h"
#include <xaudio2.h>

struct AudioContext::Audio::Core
{
	Core(NexusFieldProof proof_);
	~Core();

private:

	//xAudio2とマスターボイスを作成する
	void Init();

	//xaudio2界の心臓部のようなもの
	IXAudio2* xAudio2 = nullptr;
	//最終的に出力する音のかたまりみたいな
	IXAudio2MasteringVoice* masteringVoice = nullptr;

};

