#include "PreCompileHeader.h"
#include "GamePad.h"


//外部
#include <Xinput.h>
#pragma comment(lib,"xinput.lib")

using namespace InputTag;

namespace
{
	auto const fileName = "GamePad.cpp";
}

using namespace InputTag;

InputContext::InputInterface::GamePad::GamePad
(
	NexusFieldProof proof_,
	UINT userIndex_
) :userIndex(userIndex_)
{
	ErrorMessageOutput::Abort::DetectError
	(
		userIndex_ < XUSER_MAX_COUNT,
		"GamePadのユーザー番号が範囲外",
		fileName
	);
}

InputContext::InputInterface::GamePad::~GamePad(){}

void InputContext::InputInterface::GamePad::Update()
{
	//現在のボタンの状態をプレボタンにコピー
	preButtons = buttons;

	//未接続の間は、毎フレームは確認せず、一定フレームごとに確認する
	if (!isConnected)
	{
		if (++reconnectCounter < kReconnectInterval) return;
		reconnectCounter = 0;
	}

	//パッドの状態を取得
	XINPUT_STATE state{};
	DWORD const result = XInputGetState(userIndex, &state);
	if (result != ERROR_SUCCESS)
	{
		//接続中だったのに取得できなくなったら切断と
		if (isConnected) OnConnectionChanged(false);
		return;
	}

	//未接続から接続されたのを検知
	if (!isConnected) OnConnectionChanged(true);
	
	//各種入力を反映
	XINPUT_GAMEPAD const& pad = state.Gamepad;
	buttons = pad.wButtons;
	sticks[(UINT)Dir::kLeft]	= NormalizeStick(pad.sThumbLX, pad.sThumbLY, XINPUT_GAMEPAD_LEFT_THUMB_DEADZONE);
	sticks[(UINT)Dir::kRight]	= NormalizeStick(pad.sThumbRX, pad.sThumbRY, XINPUT_GAMEPAD_RIGHT_THUMB_DEADZONE);
	triggers[(UINT)Dir::kLeft]	= NormalizeTrigger(pad.bLeftTrigger);
	triggers[(UINT)Dir::kRight] = NormalizeTrigger(pad.bRightTrigger);

}

void InputContext::InputInterface::GamePad::OnConnectionChanged(bool isConnected_)
{
	isConnected = isConnected_;

	if (isConnected_)
	{
		Logger::ConsoleLog<Logger::kInfo>("GamePad Connected ( index: " + std::to_string(userIndex) + " )", fileName);
	}
	else
	{
		//パッドが切断されたら全て未入力状態にする
		ResetState();
		reconnectCounter = 0;
		Logger::ConsoleLog<Logger::kWarning>("GamePad Disconnected ( index: " + std::to_string(userIndex) + " )", fileName);
	}
}

void InputContext::InputInterface::GamePad::ResetState()
{
	buttons = {};
	sticks[(UINT)Dir::kLeft]	= {};
	sticks[(UINT)Dir::kRight]	= {};
	triggers[(UINT)Dir::kLeft]	= {};
	triggers[(UINT)Dir::kRight] = {};
}

Vector2 InputContext::InputInterface::GamePad::NormalizeStick
(
	short x_,
	short y_,
	short deadZone_
)
{
	//スティックの最大値
	static constexpr float kMaxValue = 32767.0f;

	Vector2 input = { float(x_) ,float(y_) };

	float deadZone = float(deadZone_);
	float inputStickMag = input.GetMagnitude();
	
	//デッドゾーンの内側は入力なしとしてリターン
	if (inputStickMag <= deadZone) return Vector2{};

	float const clampedStickMag = Comparison::Min(inputStickMag, kMaxValue);
	
	//円形のデッドゾーン: 向きを保ったまま、デッドゾーンの外側を 0〜1 に引き伸ばす
	float scaled = (clampedStickMag - deadZone) / (kMaxValue - deadZone);
	float inv_scaledMag = 1.0f / inputStickMag * scaled;

	return input * inv_scaledMag;
}

float InputContext::InputInterface::GamePad::NormalizeTrigger(unsigned char value_)
{
	static constexpr float kThreshold = float(XINPUT_GAMEPAD_TRIGGER_THRESHOLD);
	
	float value = float(value_);
	
	if (value <= kThreshold) return 0.0f;
	
	return (value - kThreshold) / (255.0f - kThreshold);
}

bool InputContext::InputInterface::GamePad::IsConnected()const 
{
	return isConnected; 
}

template<InputContext::InputInterface::GamePad::Dir dir>
Vector2 const& InputContext::InputInterface::GamePad::GetStick()const
{
	return sticks[UINT(dir)];
}

template<InputContext::InputInterface::GamePad::Dir dir>
float const& InputContext::InputInterface::GamePad::GetTrigger()const
{
	return triggers[UINT(dir)];
}


template<>
bool InputContext::InputInterface::GamePad::DetectButton<InputDetection::kTrigger>(PadButton button_)const
{
	if (button_ == PadButton::kNone) return false;

	unsigned short mask = unsigned short(button_);

	return (buttons & mask) && !(preButtons & mask);
}

template<>
bool InputContext::InputInterface::GamePad::DetectButton<InputDetection::kPress>(PadButton button_)const
{
	if (button_ == PadButton::kNone) return false;

	return (buttons & unsigned short(button_));
}

template<>
bool InputContext::InputInterface::GamePad::DetectButton<InputDetection::kRelease>(PadButton button_)const
{
	if (button_ == PadButton::kNone) return false;

	unsigned short mask = unsigned short(button_);

	return !(buttons & mask) && (preButtons & mask);
}


template
Vector2 const& InputContext::InputInterface::GamePad::GetStick <InputContext::InputInterface::GamePad::Dir::kLeft>()const;
template
Vector2 const& InputContext::InputInterface::GamePad::GetStick <InputContext::InputInterface::GamePad::Dir::kRight>()const;

template
float const& InputContext::InputInterface::GamePad::GetTrigger<InputContext::InputInterface::GamePad::Dir::kLeft>()const;
template
float const& InputContext::InputInterface::GamePad::GetTrigger<InputContext::InputInterface::GamePad::Dir::kRight>()const;
