#pragma once
#include "../Audio.h"
#include "../../../SoundType.h"


class AudioContext::Audio::SoundDebugger
{

public:

	SoundDebugger
	(
		NexusFieldProof prood_,
		Core& core_, 
		SoundLibrary& soundLibrary_
	);

	~SoundDebugger();


private:

	//全サウンドの視聴ができるようにするので、全てのサウンドデータをもとにPlaybackerを作成する
	void CreateAllSoundPlaybackers
	(
		Core& core_,
		SoundLibrary& soundLibrary_
	);

	std::array<std::map<std::string, std::unique_ptr<Playbacker>>, (UINT)SoundType::kCount> sounds;
};

