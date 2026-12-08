#pragma once
#include "../../InputContext.h"

class InputContext::InputInterface
{
	//セットアップを行う
	class Setupper;

public:

	//キーボードの入力を担当
	class KeyBoard;
	//ゲームパッドの入力を担当
	class GamePad;

	InputInterface
	(
		NexusFieldProof proof_,
		WindowContextDiplomat& windowContextDiplomat_
	);

	~InputInterface();

	//各種入力インターフェースの更新処理を呼ぶ
	void Update(NexusFieldProof proof_, AgentKey key_);


private:

	//パッド生成数
	UINT numPadInstantiated{};

	std::unique_ptr<KeyBoard> keyBoard;
	//複数パッドに対応しているが、たぶん１台しか使わんかな
	std::vector<std::unique_ptr<GamePad>> gamePads;
};

