#include "PreCompileHeader.h"
#include "SoundDataCreator.h"
#include "../SoundLibrary/SoundLibrary.h"
#include "../../../../../External/AI/Audio/SoundLoader.h"


#include "RegistryLoader/RegistryLoader.h"
#include "StringProcessing/StringProcessing.h"


namespace
{
	auto const fileName = "SoundDataCreator.cpp";
	static constexpr size_t kNumCharactersSE = 2;
	static constexpr size_t kNumCharactersBGM = 3;
	static constexpr size_t kNeedlessHyphen = 1;
}

void AudioContext::SoundDataCreator::LoadAllSoundFile
(
	NexusFieldProof proof_,
	SoundLibrary& soundLibrary_
)
{
	SoundLoaderAI::MediaFoundationSession mediaFoundationSession;

	//ジェーソンファイル一覧を取得
	std::unordered_map<std::string, std::string> soundRegistry =
		RegistryLoader::Load<RegistryLoader::RegistryFileType::kSoundFiles>();

	//レジストリーに登録してあるサウンドファイル名からbgmなのかseなのかを解析する
	//そのファイルパスをもとにSoundDataAIを作成してライブラリーにぶっこむ
	for(auto const& [name, path]: soundRegistry)
	{
		if (ParseSoundType(name) == SoundType::Tag::kSE)
		{
			soundLibrary_.Import<SoundType::Tag::kSE>
			(
				StringProcessing::CutFromEnd(name, kNumCharactersSE + kNeedlessHyphen),
				SoundLoaderAI::Load(path)
			);
		}
		else
		{
			soundLibrary_.Import<SoundType::Tag::kBGM>
			(
				StringProcessing::CutFromEnd(name, kNumCharactersBGM + kNeedlessHyphen),
				SoundLoaderAI::Load(path)
			);
		}
	}

	//中身をログでチェック
	soundLibrary_.Log();

	Logger::Log("Complete Load All Sound Files", fileName);
}

SoundType::Tag AudioContext::SoundDataCreator::ParseSoundType(std::string const& src_)const
{
	//レジストリーに登録するときに、末尾にbgmかseがついているはずなのでそれで判別する
	if (StringProcessing::CutTillDst(src_, src_.size() - kNumCharactersSE) == "se")
	{
		return SoundType::Tag::kSE;
	}

	return SoundType::Tag::kBGM;
}
