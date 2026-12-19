#pragma once
#include "../../AudioContext.h"

//忘備録　https://chatgpt.com/s/cx_6b20de0f947c819188c8b1025f0c8d4f

class DebugContextDiplomat;

class AudioContext::Audio
{
	//ソースボイスの作成、マスバーボイスの所持
	class Core;
	//サウンドデータをもとに操作をする
	class Playbacker;
	//サウンドの状態をコールバックで知らせる
	class VoiceCallback;
	//ワークスペースウィンドウでサウンド一覧を表示してサウンドを視聴する
	class SoundDebugger;


public:


	Audio(NexusFieldProof proof_, SoundLibrary& soundLibrary_);
	~Audio();


	PlaybackId PlaySE(std::string const& soundName_, float volume_ = 0.5f);
	void PlaySE(PlaybackId id_);
	void StopSE(PlaybackId id_);
	void ChangeVolumeSE(PlaybackId id_ , float volume_);

	void PlayBGM(std::string const& soundName_, bool isLoop_ = false, float volume_ = 0.5f);
	void PlayBGM();
	void StopBGM();
	void ChangeVolumeBGM(float volume_);

	void Update
	(
		NexusFieldProof proof_, 
		AgentKey key_,
		DebugContextDiplomat& debugContextDiplomat_
	);

private:

	Playbacker* FindPlaybackSE(PlaybackId id_);
	
	//なり終わったSEを止めて破棄する
	void StopFinishedSoundEffects();

	SoundLibrary& soundLibrary;
	std::unique_ptr<Core> core;
	//デバッグ用
	std::unique_ptr<SoundDebugger> soundDebugger;

	PlaybackId seCnt{};

	std::unordered_map<PlaybackId, std::unique_ptr<Playbacker>> playbackersSE;
	std::unique_ptr<Playbacker> playbackersBGM;
};


