#include "PreCompileHeader.h"
#include "KeyBoard.h"


//外部
#include "../../../../../DebugSystem/Runtime/ImGuiDebugger/ImGuiInclude.h"


using namespace InputTag;

InputContext::InputInterface::KeyBoard::KeyBoard
(
	NexusFieldProof proof_,
	IDirectInput8* directInput_,
	IDirectInputDevice8* inputDevice_
):directInput(directInput_), inputDevice(inputDevice_)
{

}

bool InputContext::InputInterface::KeyBoard::IsBlockedByImGui() const
{
#ifndef NDEBUG

	return ImGui::GetIO().WantCaptureKeyboard;

#else

	return false;

#endif
}


InputContext::InputInterface::KeyBoard::~KeyBoard()
{
	if (inputDevice) 
	{
		inputDevice->Unacquire();
		inputDevice->Release();
	}

	if(directInput) directInput->Release();
}

void InputContext::InputInterface::KeyBoard::Update()
{
	//現在キーをプレキーにコピー
	CopyKeys();

	//まずデバイスの入力情報を取得してみる
	HRESULT hr = inputDevice->GetDeviceState(sizeof(keys), keys);

	//ダメだった場合は取得しなおす
	if (FAILED(hr))
	{
		if (SUCCEEDED(inputDevice->Acquire()))
		{
			hr = inputDevice->GetDeviceState(sizeof(keys), keys);
		}

		//それでもなおだめなら、全キーを離した状態にする
		if (FAILED(hr))
		{
			memset(keys, 0, sizeof(keys));
		}
	}

	//Imguiへの入力検知
	isBlocked = IsBlockedByImGui();
}

bool InputContext::InputInterface::KeyBoard::CanInput(KeyType type_)const
{
	return !isBlocked && type_ != KeyType::kNone;
}


void InputContext::InputInterface::KeyBoard::CopyKeys()
{
	memcpy(preKeys, keys, 256);
}

template<>
bool InputContext::InputInterface::KeyBoard::Detect<InputDetection::kTrigger>(KeyType type_)const
{
	if (!CanInput(type_)) return false;

	return (keys[(UINT)type_] && !preKeys[(UINT)type_]);
}

template<>
bool InputContext::InputInterface::KeyBoard::Detect<InputDetection::kPress>(KeyType type_)const
{
	if (!CanInput(type_)) return false;

	return (keys[(UINT)type_]);
}

template<>
bool InputContext::InputInterface::KeyBoard::Detect<InputDetection::kRelease>(KeyType type_)const
{
	if (!CanInput(type_)) return false;

	return (!keys[(UINT)type_] && preKeys[(UINT)type_]);
}




