#pragma once


namespace InputTag
{
	enum class InputDetection
	{
		kTrigger,
		kRelease,
		kPress,


		kCount
	};

	inline InputDetection ToInputDetection(std::string const& name_)
	{
		static const std::unordered_map<std::string, InputTag::InputDetection> table =
		{
			{ "Trigger", InputTag::InputDetection::kTrigger },
			{ "Release", InputTag::InputDetection::kRelease },
			{ "Press",   InputTag::InputDetection::kPress }
		};

		auto it = table.find(name_);
		ErrorMessageOutput::Assert::DetectError
		(
			it != table.end(),
			name_ + "は対応してない",
			"InputDetection.h"
		);

		return it->second;
	}

	inline std::string const& DetectionName(InputDetection type_)
	{
		static std::string table[UINT(InputDetection::kCount)]
		{
			"Trigger",
			"Release",
			"Press",
		};

		return table[UINT(type_)];
	}

}
