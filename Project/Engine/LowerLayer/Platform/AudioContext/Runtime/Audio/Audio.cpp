#include "PreCompileHeader.h"
#include "Audio.h"
#include "../../SoundLibrary/SoundLibrary.h"
#include "Core/AudioCore.h"
#include "Playback/AudioPlayback.h"



AudioContext::Audio::Audio(NexusFieldProof proof_, SoundLibrary& soundLibrary_)
	:soundLibrary(soundLibrary_)
{
	core = std::make_unique<Core>(proof_);
}

AudioContext::Audio::~Audio()
{
	//全てのソースボイスを削除する
	playbackBGM.second.reset();

	for (auto& [id, playback] : playbacksSE)
	{
		playback.reset();
	}
	//コアパーツの開放、マスターボイスの破棄
	core.reset();
}

void AudioContext::Audio::Play(PlaybackId id_)
{
	auto itr = playbacksSE.find(id_);

	if (itr == playbacksSE.end()) return;

	(*itr).second->Play();
}


template<>
PlaybackId AudioContext::Audio::Play<SoundType::kSE>(std::string const& soundName_)
{
	//サウンド名からそのデータを検索
	auto const& soundData = soundLibrary.Export<SoundType::kSE>(soundName_);

	//そのサウンドデータをもとにソースボイスを作成
	playbacksSE[seCnt] = core->CreatePlayback(soundData);

	//再生
	Play(seCnt);

	return seCnt++;
}


template<>
PlaybackId AudioContext::Audio::Play<SoundType::kBGM>(std::string const& soundName_)
{
	return {};
}
