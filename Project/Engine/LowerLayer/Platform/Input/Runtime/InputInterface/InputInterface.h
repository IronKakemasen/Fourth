#pragma once
#include "../../InputContext.h"
#include "KeyBoard/KeyType.h"
#include "GamePad/PadButton.h"
#include "InputDetection.h"


#include "../../../../../Math/Vector/Vector2.h"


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

	template<InputTag::InputDetection type>
	bool DetectKey(InputTag::KeyType type_)const;

	template<InputTag::InputDetection type>
	bool DetectPad(InputTag::PadButton button_,UINT padIndex_)const;

	template<InputTag::Dir dir>
	Vector2 PadStick(UINT padIndex_)const;

	template<InputTag::Dir dir>
	float PadTrigger(UINT padIndex_)const;

private:

	GamePad const* AccessPad(UINT padIndex_)const;

	//パッド生成数
	UINT numPadInstantiated{};

	std::unique_ptr<KeyBoard> keyBoard;
	//複数パッドに対応しているが、たぶん１台しか使わんかな
	std::vector<std::unique_ptr<GamePad>> gamePads;
};

template<>
bool InputContext::InputInterface::DetectKey<InputTag::InputDetection::kTrigger>(InputTag::KeyType type_)const;
template<>
bool InputContext::InputInterface::DetectKey<InputTag::InputDetection::kPress>(InputTag::KeyType type_)const;
template<>
bool InputContext::InputInterface::DetectKey<InputTag::InputDetection::kRelease>(InputTag::KeyType type_)const;

template<>
bool InputContext::InputInterface::DetectPad<InputTag::InputDetection::kTrigger>(InputTag::PadButton button_, UINT padIndex_)const;
template<>
bool InputContext::InputInterface::DetectPad<InputTag::InputDetection::kPress>(InputTag::PadButton button_, UINT padIndex_)const;
template<>
bool InputContext::InputInterface::DetectPad<InputTag::InputDetection::kRelease>(InputTag::PadButton button_, UINT padIndex_)const;

template<>
Vector2 InputContext::InputInterface::PadStick<InputTag::Dir::kLeft>(UINT padIndex_)const;
template<>
Vector2 InputContext::InputInterface::PadStick<InputTag::Dir::kRight>(UINT padIndex_)const;

template<>
float InputContext::InputInterface::PadTrigger<InputTag::Dir::kRight>(UINT padIndex_)const;
template<>
float InputContext::InputInterface::PadTrigger<InputTag::Dir::kLeft>(UINT padIndex_)const;

