#pragma once

namespace InputTag
{
	enum class PadButton
	{
		kDPadUp = 0x0001,
		kDPadDown = 0x0002,
		kDPadLeft = 0x0004,
		kDPadRight = 0x0008,
		kStart = 0x0010,
		kBack = 0x0020,
		//左スティックの押し込み
		kLeftStick = 0x0040,
		//右バージョン
		kRightStick = 0x0080,
		kLB = 0x0100,
		kRB = 0x0200,
		kA = 0x1000,
		kB = 0x2000,
		kX = 0x4000,
		kY = 0x8000
	};

	inline std::vector<std::string> const& WatchAllPadButtonNames()
	{
		static std::vector<std::string> allNames =
		{
			"DPadUp",
			"DPadDown",
			"DPadLeft",
			"DPadRight",
			"START",
			"BACK",
			"L3",
			"R3",
			"LB",
			"RB",
			"A",
			"B",
			"X",
			"Y"
		};

		return allNames;
	}

	inline std::string const& PadButtonNameTable(PadButton type_)
	{
		static std::unordered_map<PadButton, std::string> table =
		{
			{ PadButton::kDPadUp,    "DPadUp" },
			{ PadButton::kDPadDown,  "DPadDown" },
			{ PadButton::kDPadLeft,  "DPadLeft" },
			{ PadButton::kDPadRight, "DPadRight" },

			{ PadButton::kStart,     "START" },
			{ PadButton::kBack,      "BACK" },

			{ PadButton::kLeftStick,  "L3" },
			{ PadButton::kRightStick, "R3" },

			{ PadButton::kLB, "LB" },
			{ PadButton::kRB, "RB" },

			{ PadButton::kA, "A" },
			{ PadButton::kB, "B" },
			{ PadButton::kX, "X" },
			{ PadButton::kY, "Y" }
		};

		return table[type_];
	}
}
