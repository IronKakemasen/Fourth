#pragma once
#include "../../AudioContext.h"

class DebugContextDiplomat;

class AudioContext::ExecutionAgent
{
public:

	ExecutionAgent(NexusFieldProof proof_, Audio& audio_);

	//Audioクラスの更新処理を呼ぶ
	void UpdateAudio(NexusFieldProof proof_, DebugContextDiplomat& debugContextDiplomat_);

private:


	Audio& audio;
};

