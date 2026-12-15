#include "PreCompileHeader.h"
#include "AudioExecutionAgent.h"
#include "../../Runtime/Audio/Audio.h"


AudioContext::ExecutionAgent::ExecutionAgent(NexusFieldProof proof_, Audio& audio_)
	:audio(audio_)
{

}

void AudioContext::ExecutionAgent::UpdateAudio
(
	NexusFieldProof proof_,
	DebugContextDiplomat& debugContextDiplomat_
)
{
	audio.Update(proof_, AgentKey{}, debugContextDiplomat_);
}
