#include "PreCompileHeader.h"
#include "SoundDebugger.h"
#include "../../../SoundLibrary/SoundLibrary.h"
#include "../Core/AudioCore.h"
#include "../Playbacker/AudioPlaybacker.h"

AudioContext::Audio::SoundDebugger::SoundDebugger
(
	NexusFieldProof prood_,
	Core& core_,
	SoundLibrary& soundLibrary_
)
{

}

AudioContext::Audio::SoundDebugger::~SoundDebugger()
{

}

void AudioContext::Audio::SoundDebugger::CreateAllSoundPlaybackers
(
	Core& core_,
	SoundLibrary& soundLibrary_
)
{
	auto& bgmMap = sounds[(UINT)SoundType::kBGM];
	auto& seMap = sounds[(UINT)SoundType::kSE];

	auto const& bgmDataMap = soundLibrary_.WatchMap<SoundType::kBGM>();
	auto const& seDataMap = soundLibrary_.WatchMap<SoundType::kSE>();

	for (auto const& [name, data] : bgmDataMap)
	{
		bgmMap[name] = core_.CreatePlayback(data, false);
	}

	for (auto const& [name, data] : seDataMap)
	{
		seMap[name] = core_.CreatePlayback(data, false);
	}

}

