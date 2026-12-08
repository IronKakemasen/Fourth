#pragma once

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

