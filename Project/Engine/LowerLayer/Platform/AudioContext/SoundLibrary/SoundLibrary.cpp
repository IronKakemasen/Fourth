#include "PreCompileHeader.h"
#include "SoundLibrary.h"


AudioContext::SoundLibrary::SoundLibrary(NexusFieldProof proof_)
{

}

void AudioContext::SoundLibrary::Import(std::string const& name_, SoundDataAI data_)
{
	ErrorMessageOutput::Assert::DetectError
	(
		soundMap.find(name_) == soundMap.end(),
		"サウンドファイル：" + name_ + "が名前被りしている",
		"SoundLibrary.cpp"
	);

	soundMap[name_] = data_;
}
