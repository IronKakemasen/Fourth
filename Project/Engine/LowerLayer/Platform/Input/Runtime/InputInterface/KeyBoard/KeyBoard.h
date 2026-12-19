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

	~KeyBoard();

	//実際の入力をkeysに反映させる
	void Update();

	//InputDetectionに応じた入力の検知
	template<InputTag::InputDetection type>
	bool Detect(InputTag::KeyType type_)const;


private:

	//現在キーをprekeysにコピーする
	void CopyKeys();
	//ImGuiに入力の主導権が持ってかれてないか返す
	bool IsBlockedByImGui() const;

	BYTE keys[256] = {};
	BYTE preKeys[256] = {};

	IDirectInput8* directInput = nullptr;
	IDirectInputDevice8* inputDevice = nullptr;

	//imGuiに入力の主導権を持ってかれているかどうか
	bool isBlocked{};

	//例外的に入力を中断ケースがあるので
	bool CanInput(InputTag::KeyType type_)const;
};

template<>
bool InputContext::InputInterface::KeyBoard::Detect<InputTag::InputDetection::kTrigger>(InputTag::KeyType type_)const;
template<>
bool InputContext::InputInterface::KeyBoard::Detect<InputTag::InputDetection::kPress>(InputTag::KeyType type_)const;
template<>
bool InputContext::InputInterface::KeyBoard::Detect<InputTag::InputDetection::kRelease>(InputTag::KeyType type_)const;

