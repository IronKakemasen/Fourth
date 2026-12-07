#include "PreCompileHeader.h"
#include "KeyBoard.h"


InputContext::InputInterface::KeyBoard::KeyBoard
(
	NexusFieldProof proof_,
	IDirectInput8* directInput_,
	IDirectInputDevice8* inputDevice_
):directInput(directInput_), inputDevice(inputDevice_)
{

}



void InputContext::InputInterface::KeyBoard::CopyKeys()
{
	memcpy(preKeys, keys, 256);
}

template<>
bool InputContext::InputInterface::KeyBoard::Detect<InputDetection::kTrigger>(KeyType type_)
{
	return (keys[(UINT)type_] && !preKeys[(UINT)type_]);
}

template<>
bool InputContext::InputInterface::KeyBoard::Detect<InputDetection::kPress>(KeyType type_)
{
	return (keys[(UINT)type_]);
}

template<>
bool InputContext::InputInterface::KeyBoard::Detect<InputDetection::kRelease>(KeyType type_)\
{
	return (!keys[(UINT)type_] && preKeys[(UINT)type_]);
}




template<>
bool InputContext::InputInterface::KeyBoard::Detect<InputDetection::kTrigger>(KeyType type_);
template<>
bool InputContext::InputInterface::KeyBoard::Detect<InputDetection::kPress>(KeyType type_);
template<>
bool InputContext::InputInterface::KeyBoard::Detect<InputDetection::kRelease>(KeyType type_);
