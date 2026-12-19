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
