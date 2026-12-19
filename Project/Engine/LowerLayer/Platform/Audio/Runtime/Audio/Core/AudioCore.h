#pragma once
#include "../Audio.h"
#include <xaudio2.h>

struct SoundDataAI;

class AudioContext::Audio::Core
{
public:

	Core(NexusFieldProof proof_);
	~Core();

	//ソースボイスの作成とそのバッファの作成。
	std::unique_ptr<Playbacker> CreatePlayback
	(
		SoundDataAI const& soundData_,
		bool isLoop_
	);

private:

	//xAudio2とマスターボイスを作成する
	void Init();

	//xaudio2界の心臓部のようなもの
	IXAudio2* xAudio2 = nullptr;
	//最終的に出力する音のかたまりみたいな
	IXAudio2MasteringVoice* masteringVoice = nullptr;

};

