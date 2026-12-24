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
		kY = 0x8000,


		kNone = 0xffff
	};

	enum class Dir
	{
		kLeft,
		kRight
	};

	inline PadButton ToPadButton(std::string const& name_)
	{
		static const std::unordered_map<std::string, InputTag::PadButton> table =
		{
			{ "DPadUp", InputTag::PadButton::kDPadUp },
			{ "DPadDown", InputTag::PadButton::kDPadDown },
			{ "DPadLeft", InputTag::PadButton::kDPadLeft },
			{ "DPadRight", InputTag::PadButton::kDPadRight },
			{ "Start", InputTag::PadButton::kStart },
			{ "Back", InputTag::PadButton::kBack },
			{ "LeftStick", InputTag::PadButton::kLeftStick },
			{ "RightStick", InputTag::PadButton::kRightStick },
			{ "LB", InputTag::PadButton::kLB },
			{ "RB", InputTag::PadButton::kRB },
			{ "A", InputTag::PadButton::kA },
			{ "B", InputTag::PadButton::kB },
			{ "X", InputTag::PadButton::kX },
			{ "Y", InputTag::PadButton::kY },
			{ "None", InputTag::PadButton::kNone }
		};

		auto it = table.find(name_);
		ErrorMessageOutput::Assert::DetectError
		(
			it != table.end(),
			name_ + "は対応してない",
			"PadButton.h"
		);

		return it->second;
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
			{ PadButton::kY, "Y" },

			{ PadButton::kNone, "None" }

		};

		return table[type_];
	}

	inline std::vector<std::string> const& WatchAllPadButtonNames()
	{
		static std::vector<std::string> allNames =
		{
			PadButtonNameTable(PadButton::kDPadUp),
			PadButtonNameTable(PadButton::kDPadDown),
			PadButtonNameTable(PadButton::kDPadLeft),
			PadButtonNameTable(PadButton::kDPadRight),

			PadButtonNameTable(PadButton::kStart),
			PadButtonNameTable(PadButton::kBack),

			PadButtonNameTable(PadButton::kLeftStick),
			PadButtonNameTable(PadButton::kRightStick),

			PadButtonNameTable(PadButton::kLB),
			PadButtonNameTable(PadButton::kRB),

			PadButtonNameTable(PadButton::kA),
			PadButtonNameTable(PadButton::kB),
			PadButtonNameTable(PadButton::kX),
			PadButtonNameTable(PadButton::kY),

			PadButtonNameTable(PadButton::kNone)
		};

		return allNames;
	}

	inline std::vector<PadButton> const& WatchAllPadButtons()
	{
		static std::vector<PadButton> allPadButtons = 
		{
			PadButton::kDPadUp,
			PadButton::kDPadDown,
			PadButton::kDPadLeft,
			PadButton::kDPadRight,

			PadButton::kStart,
			PadButton::kBack,

			PadButton::kLeftStick,
			PadButton::kRightStick,

			PadButton::kLB,
			PadButton::kRB,

			PadButton::kA,
			PadButton::kB,
			PadButton::kX,
			PadButton::kY
		};

		return allPadButtons;
	}
}
