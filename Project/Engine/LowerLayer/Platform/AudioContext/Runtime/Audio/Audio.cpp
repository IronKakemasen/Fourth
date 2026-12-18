#include "PreCompileHeader.h"
#include "Audio.h"
#include "../../SoundLibrary/SoundLibrary.h"
#include "Core/AudioCore.h"
#include "Playbacker/AudioPlaybacker.h"
#include "SoundDebugger/SoundDebugger.h"

namespace
{
	auto const fileName = "Audio.cpp";
}


AudioContext::Audio::Audio(NexusFieldProof proof_, SoundLibrary& soundLibrary_)
	:soundLibrary(soundLibrary_)
{
	core = std::make_unique<Core>(proof_);
	Logger::Log("INstantiate: Core", fileName);

#ifndef NDEBUG

	soundDebugger = std::make_unique<SoundDebugger>(proof_, *core ,soundLibrary_);
	Logger::Log("INstantiate: SoundDebugger", fileName);

#endif // !NDEBUG

}

AudioContext::Audio::~Audio()
{
	//全てのソースボイスを削除する
	playbackersBGM.reset();

	for (auto& [id, Playbacker] : playbackersSE)
	{
		Playbacker.reset();
	}

	soundDebugger.reset();

	//コアパーツの開放、マスターボイスの破棄
	core.reset();
}

void AudioContext::Audio::Update
(
	NexusFieldProof proof_, 
	AgentKey key_,
	DebugContextDiplomat& debugContextDiplomat_
)
{
	//なり終わったSEを止めて破棄する
	StopFinishedSoundEffects();

	//サウンドのデバッグ
#ifndef NDEBUG

	soundDebugger->Update(debugContextDiplomat_);

#endif // !NDEBUG
}

void AudioContext::Audio::PlaySE(PlaybackId id_)
{
	Playbacker* dst = FindPlaybackSE(id_);
	if (!dst)return;

	dst->Play();
}

void AudioContext::Audio::StopSE(PlaybackId id_)
{
	Playbacker* dst = FindPlaybackSE(id_);
	if (!dst)return;

	dst->Stop();
}

AudioContext::Audio::Playbacker* AudioContext::Audio::FindPlaybackSE(PlaybackId id_)
{
	auto itr = playbackersSE.find(id_);

	if (itr == playbackersSE.end()) return nullptr;

	return (*itr).second.get();
}

void AudioContext::Audio::ChangeVolumeSE(PlaybackId id_, float volume_)
{
	Playbacker* dst = FindPlaybackSE(id_);
	if (!dst)return;

	dst->ChangeVolume(volume_);
}

void AudioContext::Audio::ChangeVolumeBGM(float volume_)
{
	if (playbackersBGM) playbackersBGM->ChangeVolume(volume_);
}

void AudioContext::Audio::PlayBGM()
{
	if (playbackersBGM) playbackersBGM->Play();
}

void AudioContext::Audio::StopBGM()
{
	if (playbackersBGM) playbackersBGM->Stop();
}

PlaybackId AudioContext::Audio::PlaySE(std::string const& soundName_, float volume_)
{
	//サウンド名からそのデータを検索
	auto const& soundData = soundLibrary.Export<SoundType::Tag::kSE>(soundName_);

	//そのサウンドデータをもとにソースボイスを作成
	playbackersSE[seCnt] = core->CreatePlayback(soundData, false);

	//再生
	playbackersSE[seCnt]->ChangeVolume(volume_);
	playbackersSE[seCnt]->Play();

	return seCnt++;
}

void AudioContext::Audio::PlayBGM(std::string const& soundName_, bool isLoop_, float volume_)
{
	//サウンド名からそのデータを検索
	auto const& soundData = soundLibrary.Export<SoundType::Tag::kBGM>(soundName_);

	playbackersBGM = core->CreatePlayback(soundData, isLoop_);

	playbackersBGM->ChangeVolume(volume_);
	playbackersBGM->Play();
}

void AudioContext::Audio::StopFinishedSoundEffects()
{
	for (auto it = playbackersSE.begin(); it != playbackersSE.end();)
	{
		if (it->second->IsFinished())
		{
			it->second->Stop();
			it = playbackersSE.erase(it);
		}
		else
		{
			++it;
		}
	}
}

