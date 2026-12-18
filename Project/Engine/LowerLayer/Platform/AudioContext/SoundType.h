#pragma once

namespace SoundType
{
	enum class Tag
	{
		kSE,
		kBGM,
		kCount
	};

	inline std::string const& SoundTagName(Tag tag_)
	{
		ErrorMessageOutput::Assert::DetectError
		(
			tag_ != Tag::kCount,
			"kCount選択しないで",
			"SoundType.h"
		);

		static std::string table[UINT(Tag::kCount)]
		{
			"SE",
			"BGM"
		};

		return table[UINT(tag_)];
	}

}


