#pragma once
#include "../AudioContext.h"
#include "../SoundType.h"


class AudioContext::SoundDataCreator
{
public:

	void LoadAllSoundFile
	(
		NexusFieldProof proof_,
		SoundLibrary& soundLibrary_
	);


private:

	//ファイル名から、bgmなのかseなのかを解析する
	SoundType::Tag ParseSoundType(std::string const& src_)const;


};

