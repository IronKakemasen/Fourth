#include "PreCompileHeader.h"
#include "InputInterface.h"
#include "KeyBoard/KeyBoard.h"
#include "GamePad/GamePad.h"
#include "InputSetupper/InputSetupper.h"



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
	Logger::Log("Instanriate: KeyBoard", fileName);

	gamePads.emplace_back(std::make_unique<GamePad>(proof_, numPadInstantiated++));
	Logger::Log("Instanriate: GamePad[" + std::to_string(numPadInstantiated - 1) + "]", fileName);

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

