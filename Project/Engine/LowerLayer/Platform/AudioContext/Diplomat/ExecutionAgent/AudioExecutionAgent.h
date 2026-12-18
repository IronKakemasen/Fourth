#pragma once
#include "../../AudioContext.h"

class DebugContextDiplomat;

class AudioContext::ExecutionAgent
{
public:

	struct SceneContextProof;

	ExecutionAgent(NexusFieldProof proof_, Audio& audio_, FSDispatcher& fsDispatcher_);

	//Audioクラスの更新処理を呼ぶ
	void UpdateAudio(NexusFieldProof proof_, DebugContextDiplomat& debugContextDiplomat_);

	//シーンに前線システムを割り当てる
	FrontlineSystems* DispatchFrontlineSystems(SceneContextProof proof_);

private:

	Audio& audio;
	FSDispatcher& fsDispatcher;
};

