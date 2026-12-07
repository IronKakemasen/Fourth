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

	//各種入力インターフェースの更新処理を呼ぶ
	void Update(NexusFieldProof proof_, AgentKey key_);


private:

	std::unique_ptr<KeyBoard> keyBoard;

};

