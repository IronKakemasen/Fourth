#pragma once
#include "../InputInterface.h"


class InputContext::InputInterface::Setupper
{
	friend class InputInterface;

	//キーボードクラスのセットアップ
	static std::unique_ptr<KeyBoard> SetupKeyBoard
	(
		NexusFieldProof proof_,
		WindowContextDiplomat& windowContextDiplomat_
	);


};

