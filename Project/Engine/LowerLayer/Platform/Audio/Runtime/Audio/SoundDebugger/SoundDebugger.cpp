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
	//視聴用サウンドプレイバッカを作る
	CreateAllSoundPlaybackers(core_, soundLibrary_);


}

AudioContext::Audio::SoundDebugger::~SoundDebugger()
{

}

void AudioContext::Audio::SoundDebugger::Update(DebugContextDiplomat& debugContextDiplomat_)
{
	auto selectedSoundTag = workspaceWindow.ExpandToolsInWindow(sounds,debugContextDiplomat_);

	inspectorWindow.ShowSooundInfoInInWindow(sounds, selectedSoundTag, debugContextDiplomat_);
}


void AudioContext::Audio::SoundDebugger::CreateAllSoundPlaybackers
(
	Core& core_,
	SoundLibrary& soundLibrary_
)
{
	auto& bgmMap = sounds[(UINT)SoundType::Tag::kBGM];
	auto& seMap = sounds[(UINT)SoundType::Tag::kSE];

	auto const& bgmDataMap = soundLibrary_.WatchMap<SoundType::Tag::kBGM>();
	auto const& seDataMap = soundLibrary_.WatchMap<SoundType::Tag::kSE>();

	for (auto const& [name, data] : bgmDataMap)
	{
		bgmMap[name] = core_.CreatePlayback(data, false);
	}

	for (auto const& [name, data] : seDataMap)
	{
		seMap[name] = core_.CreatePlayback(data, false);
	}

}

