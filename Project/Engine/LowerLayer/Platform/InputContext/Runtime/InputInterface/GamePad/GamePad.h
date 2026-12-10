#pragma once
#include "../InputInterface.h"
#include "PadButton.h"
#include "../InputDetection.h"


#include "../../../../../../Math/Vector/Vector2.h"


class InputContext::InputInterface::GamePad
{
public:

	enum Dir
	{
		kLeft,
		kRight
	};

	GamePad
	(
		NexusFieldProof proof_,
		UINT userIndex_
	);

	~GamePad();

	//実際の入力を反映させる
	void Update();

	//InputDetectionに応じた入力の検知
	//ボタン偏
	template<InputTag::InputDetection type>
	bool DetectButton(InputTag::PadButton button_)const;
	//スティック編
	template<Dir dir>
	Vector2 const& GetStick()const;
	//トリガーボタン偏
	template<Dir dir>
	float const& GetTrigger()const;

	//パッドが接続されているか
	bool IsConnected()const;
	
private:

	//トリガー(0〜255)をしきい値で補正して0〜1にする
	float NormalizeTrigger(unsigned char value_);

	//スティック(-32768〜32767)をデッドゾーンで補正して-1〜1にする
	Vector2 NormalizeStick(short x_, short y_, short deadZone_);

	//接続状態の変化を反映する
	void OnConnectionChanged(bool isConnected_);

	//全ての状態を未入力にする
	void ResetState();

	//担当するパッドの番号(0〜3)
	UINT const userIndex;
	//接続されているかどうか
	bool isConnected = false;

	//未接続の間に毎フレーム確認する必要が無いので一定フレームごとに確認する
	static constexpr UINT kReconnectInterval = 60;	
	UINT reconnectCounter = kReconnectInterval;
		
	//左右のスティック
	std::array<Vector2, 2> sticks;

	//LT/RT
	std::array<float, 2> triggers{};

	//ボタン検知用
	unsigned short buttons = 0;
	unsigned short preButtons = 0;
};


template<>
bool InputContext::InputInterface::GamePad::DetectButton<InputTag::InputDetection::kTrigger>(InputTag::PadButton button_)const;
template<>
bool InputContext::InputInterface::GamePad::DetectButton<InputTag::InputDetection::kPress>(InputTag::PadButton button_)const;
template<>
bool InputContext::InputInterface::GamePad::DetectButton<InputTag::InputDetection::kRelease>(InputTag::PadButton button_)const;