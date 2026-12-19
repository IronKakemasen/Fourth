#include "PreCompileHeader.h"
#include "AudioContext.h"
#include "SoundLibrary/SoundLibrary.h"
#include "SoundDataCreator/SoundDataCreator.h"
#include "Runtime/Audio/Audio.h"
#include "Diplomat/AudioContextDiplomat.h"
#include "Diplomat/ExecutionAgent/AudioExecutionAgent.h"
#include "FSDispatcher/AudioFSDispatcher.h"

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

	fsDispatcher = std::make_unique<FSDispatcher>(proof_, *audio);
	Logger::Log("Instantiate: FSDispatcher", fileName);

	diplomat = std::make_unique<AudioContextDiplomat>
	(
			proof_,
			std::make_unique<ExecutionAgent>(proof_, *audio,*fsDispatcher)
	);
	Logger::Log("Instantiate: Diplomat", fileName);
	Logger::Log("Instantiate: ExecutionAgent", fileName);



	Logger::End("AudioContext: Constructor");

}

AudioContext::~AudioContext()
{

}

