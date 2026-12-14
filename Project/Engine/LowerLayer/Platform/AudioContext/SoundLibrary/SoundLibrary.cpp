#include "PreCompileHeader.h"
#include "SoundLibrary.h"


namespace
{
	auto const fileName = "SoundLibrary.cpp";
}

AudioContext::SoundLibrary::SoundLibrary(NexusFieldProof proof_)
{

}

template<SoundType type>
void AudioContext::SoundLibrary::Import(std::string const& name_, SoundDataAI data_)
{
	auto& dstMap = soundMaps[(UINT)type];

	ErrorMessageOutput::Assert::DetectError
	(
		dstMap.find(name_) == dstMap.end(),
		"サウンドファイル：" + name_ + "が名前被りしている",
		fileName
	);

	dstMap[name_] = std::move(data_);
}

template<SoundType type>
SoundDataAI const& AudioContext::SoundLibrary::Export(std::string const& name_)
{
	auto& dstMap = soundMaps[(UINT)type];

#ifdef _DEBUG

	ErrorMessageOutput::Assert::DetectError
	(
		dstMap.find(name_) != dstMap.end(),
		"サウンドファイル：" + name_ + "がない",
		fileName
	);

#endif // _DEBUG

	return dstMap[name_];
}





template
void AudioContext::SoundLibrary::Import<SoundType::kBGM>(std::string const& name_, SoundDataAI data_);
template
void AudioContext::SoundLibrary::Import<SoundType::kSE>(std::string const& name_, SoundDataAI data_);

template
SoundDataAI const& AudioContext::SoundLibrary::Export<SoundType::kBGM>(std::string const& name_);
template
SoundDataAI const& AudioContext::SoundLibrary::Export<SoundType::kSE>(std::string const& name_);

