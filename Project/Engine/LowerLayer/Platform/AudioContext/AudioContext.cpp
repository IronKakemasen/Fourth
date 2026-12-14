#include "PreCompileHeader.h"
#include "AudioContext.h"
#include "SoundLibrary/SoundLibrary.h"
#include "SoundDataCreator/SoundDataCreator.h"
#include "Runtime/Audio/Audio.h"


namespace
{
	auto const fileName = "AudioContext.cpp";
}


AudioContext::AudioContext(NexusFieldProof proof_)
{
	Logger::Entry("AudioContext: Constructor");

	soundLibrary = std::make_unique<SoundLibrary>(proof_);
	Logger::Log("Instantiate: SoundLibrary", fileName);

	//ここですべでのサウンドファイルを読み込む
	SoundDataCreator soundDataCreator;
	soundDataCreator.LoadAllSoundFile(proof_, *soundLibrary);

	audio = std::make_unique<Audio>(proof_, *soundLibrary);
	Logger::Log("Instantiate: Audio", fileName);


	Logger::End("AudioContext: Constructor");

}

AudioContext::~AudioContext()
{

}

