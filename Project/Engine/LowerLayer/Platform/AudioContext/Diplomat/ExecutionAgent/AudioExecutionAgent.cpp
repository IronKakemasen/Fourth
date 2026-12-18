#include "PreCompileHeader.h"
#include "AudioExecutionAgent.h"
#include "AudioAgentLicences.h"
#include "../../Runtime/Audio/Audio.h"
#include "../../FSDispatcher/AudioFSDispatcher.h"

AudioContext::ExecutionAgent::ExecutionAgent(NexusFieldProof proof_, Audio& audio_, FSDispatcher& fsDispatcher_)
	:audio(audio_), fsDispatcher(fsDispatcher_)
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

AudioContext::FrontlineSystems* AudioContext::ExecutionAgent::DispatchFrontlineSystems(SceneContextProof proof_)
{
	return fsDispatcher.Dispatch(AgentKey{});
}
