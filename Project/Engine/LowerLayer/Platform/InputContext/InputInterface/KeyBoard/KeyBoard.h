#pragma once
#include "../InputInterface.h"
#include "KeyType.h"
#include "../InputDetection.h"


#define DIRECTINPUT_VERSION 0x0800
#include <dinput.h>

class InputContext::InputInterface::KeyBoard
{
public:

	KeyBoard
	(
		NexusFieldProof proof_,
		IDirectInput8* directInput_,
		IDirectInputDevice8* inputDevice_
	);

	//InputDetectionに応じた入力の検知
	template<InputDetection type>
	bool Detect(KeyType type_);

	//現在キーをprekeysにコピーする
	void CopyKeys();

private:

	BYTE keys[256] = {};
	BYTE preKeys[256] = {};

	IDirectInput8* directInput = nullptr;
	IDirectInputDevice8* inputDevice = nullptr;

};

