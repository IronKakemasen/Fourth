#include "PreCompileHeader.h"
#include "Audio.h"
#include "Core/AudioCore.h"
#include "Playback/AudioPlayback.h"



AudioContext::Audio::Audio(NexusFieldProof proof_, SoundLibrary& soundLibrary_)
	:soundLibrary(soundLibrary_)
{

}

AudioContext::Audio::~Audio()
{
	//全てのソースボイスを削除する

	core.reset();
}