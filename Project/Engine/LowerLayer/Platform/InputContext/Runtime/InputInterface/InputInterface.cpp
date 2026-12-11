#include "PreCompileHeader.h"
#include "InputInterface.h"
#include "KeyBoard/KeyBoard.h"
#include "GamePad/GamePad.h"
#include "InputSetupper/InputSetupper.h"


using namespace InputTag;

namespace
{
	auto const fileName = "InputInterface.cpp";
}

InputContext::InputInterface::InputInterface
(
	NexusFieldProof proof_,
	WindowContextDiplomat& windowContextDiplomat_
)
{
	keyBoard = Setupper::SetupKeyBoard(proof_, windowContextDiplomat_);
	Logger::Log("Instantiate: KeyBoard", fileName);

	gamePads.emplace_back(std::make_unique<GamePad>(proof_, numPadInstantiated++));
	Logger::Log("Instantiate: GamePad[" + std::to_string(numPadInstantiated - 1) + "]", fileName);

}

InputContext::InputInterface::~InputInterface()
{

}

void InputContext::InputInterface::Update(NexusFieldProof proof_, AgentKey key_)
{
	keyBoard->Update();

	for (auto& gamePad : gamePads)
	{
		gamePad->Update();
	}

}


template<>
bool InputContext::InputInterface::DetectKey<InputDetection::kTrigger>(KeyType type_)const
{
	return keyBoard->Detect<InputDetection::kTrigger>(type_);
}

template<>
bool InputContext::InputInterface::DetectKey<InputDetection::kPress>(KeyType type_)const
{
	return keyBoard->Detect<InputDetection::kPress>(type_);
}

template<>
bool InputContext::InputInterface::DetectKey<InputDetection::kRelease>(KeyType type_)const
{
	return keyBoard->Detect<InputDetection::kRelease>(type_);
}



template<>
float InputContext::InputInterface::PadTrigger<Dir::kRight>(UINT padIndex_)const
{
	auto* dstPad = AccessPad(padIndex_);
	if (!dstPad) return {};

	return dstPad->GetTrigger<Dir::kRight>();
}

template<>
float InputContext::InputInterface::PadTrigger<InputTag::Dir::kLeft>(UINT padIndex_)const
{
	auto* dstPad = AccessPad(padIndex_);
	if (!dstPad) return {};

	return dstPad->GetTrigger<Dir::kLeft>();
}



template<>
Vector2 InputContext::InputInterface::PadStick<Dir::kLeft>(UINT padIndex_)const
{
	auto* dstPad = AccessPad(padIndex_);
	if (!dstPad) return {};

	return dstPad->GetStick<Dir::kLeft>();
}

template<>
Vector2 InputContext::InputInterface::PadStick<Dir::kRight>(UINT padIndex_)const
{
	auto* dstPad = AccessPad(padIndex_);
	if (!dstPad) return {};

	return dstPad->GetStick<Dir::kRight>();
}


template<>
bool InputContext::InputInterface::DetectPad<InputDetection::kTrigger>(PadButton button_, UINT padIndex_)const
{
	auto* dstPad = AccessPad(padIndex_);
	if (!dstPad) return {};

	return dstPad->DetectButton<InputDetection::kTrigger>(button_);
}

template<>
bool InputContext::InputInterface::DetectPad<InputDetection::kPress>(PadButton button_, UINT padIndex_)const
{
	auto* dstPad = AccessPad(padIndex_);
	if (!dstPad) return {};

	return dstPad->DetectButton<InputDetection::kPress>(button_);
}

template<>
bool InputContext::InputInterface::DetectPad<InputDetection::kRelease>(PadButton button_, UINT padIndex_)const
{
	auto* dstPad = AccessPad(padIndex_);
	if (!dstPad) return {};

	return dstPad->DetectButton<InputDetection::kRelease>(button_);
}

InputContext::InputInterface::GamePad const* InputContext::InputInterface::AccessPad(UINT padIndex_)const
{
	ErrorMessageOutput::Abort::DetectError
	(
		padIndex_ < numPadInstantiated,
		"パッド添え字ーオーバー検知",
		fileName
	);


	if (!gamePads[padIndex_]->IsConnected()) return nullptr;

	return gamePads[padIndex_].get();

}
