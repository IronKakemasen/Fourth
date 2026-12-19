#include "PreCompileHeader.h"
#include "SoundLibrary.h"


namespace
{
	auto const fileName = "SoundLibrary.cpp";
}

AudioContext::SoundLibrary::SoundLibrary(NexusFieldProof proof_)
{

}

template<SoundType::Tag type>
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

template<SoundType::Tag type>
SoundDataAI const& AudioContext::SoundLibrary::Export(std::string const& name_)const
{
	auto& dstMap = soundMaps.at((UINT)type);

#ifdef _DEBUG

	ErrorMessageOutput::Assert::DetectError
	(
		dstMap.find(name_) != dstMap.end(),
		"サウンドファイル：" + name_ + "がない",
		fileName
	);

#endif // _DEBUG

	return dstMap.at(name_);
}

void AudioContext::SoundLibrary::Log()const
{
#ifdef _DEBUG

	Logger::Log("===-- Lists of Loaded Sounds Files --===", fileName);

	for (UINT i{};i < (UINT)SoundType::Tag::kCount;++i)
	{
		auto const& dstMap = soundMaps.at(i);

		std::string typeName = "< " + SoundType::SoundTagName(SoundType::Tag(i)) + " >";
		Logger::Log(typeName);
		
		std::string names{};
		UINT cnt{};
		for(auto const& [name,data]: dstMap)
		{
			names += name + ",";
			if (++cnt % 3 == 0)names += "\n";
		}

		Logger::Log(names);
	}
#endif // _DEBUG

}

template<SoundType::Tag type>
std::unordered_map<std::string, SoundDataAI> const& AudioContext::SoundLibrary::WatchMap()const
{
	return soundMaps[(UINT)type];
}



template
void AudioContext::SoundLibrary::Import<SoundType::Tag::kBGM>(std::string const& name_, SoundDataAI data_);
template
void AudioContext::SoundLibrary::Import<SoundType::Tag::kSE>(std::string const& name_, SoundDataAI data_);

template
SoundDataAI const& AudioContext::SoundLibrary::Export<SoundType::Tag::kBGM>(std::string const& name_)const;
template
SoundDataAI const& AudioContext::SoundLibrary::Export<SoundType::Tag::kSE>(std::string const& name_)const;


template
std::unordered_map<std::string, SoundDataAI> const& AudioContext::SoundLibrary::WatchMap<SoundType::Tag::kBGM>()const;
template
std::unordered_map<std::string, SoundDataAI> const& AudioContext::SoundLibrary::WatchMap<SoundType::Tag::kSE>()const;


