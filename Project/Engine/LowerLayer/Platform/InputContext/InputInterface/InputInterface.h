#pragma once
#include "../InputContext.h"

class InputContext::InputInterface
{
	//セットアップを行う
	class Setupper;

public:

	//キーボードの入力を担当
	class KeyBoard;


	InputInterface
	(
		NexusFieldProof proof_,
		WindowContextDiplomat& windowContextDiplomat_
	);

	~InputInterface();


private:

	std::unique_ptr<KeyBoard> keyBoard;

};

