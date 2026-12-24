#pragma once
#include "../../InputContext.h"
#include "../InputInterface/GamePad/PadButton.h"
#include "../InputInterface/KeyBoard/KeyType.h"
#include "../InputInterface/InputDetection.h"

class InputContext::ActionDetector
{
public:

	//アクション名でマッピングした入力の反応を返す
	bool HasActionActivated
	(
		MappedInput const& mappedInput_,
		InputInterface const& inputInterface_,
		std::string const& action_, 
		UINT padIndex_
	)const;

private:

	//action_でマッピングした入力のまとまりのうち1つでも成立していればtrueを返す
	template<typename InputType>
	bool InquiryWithDeviceInputs
	(
		MappedInput const& mappedInput_,
		InputInterface const& inputInterface_,
		std::string const& action_,
		UINT padIndex_
	)const;

	//入力を指定された検知方法で判定する
	bool DetectKeyInput
	(
		InputInterface const& inputInterface_, 
		InputTag::KeyType key_, 
		InputTag::InputDetection detection_
	)const;

	bool DetectPadInput
	(
		InputInterface const& inputInterface_, 
		InputTag::PadButton button_,
		InputTag::InputDetection detection_, 
		UINT padIndex_
	)const;

};


template<>
bool InputContext::ActionDetector::InquiryWithDeviceInputs<InputTag::PadButton>
(
	MappedInput const& mappedInput_,
	InputInterface const& inputInterface_,
	std::string const& action_,
	UINT padIndex_
)const;
template<>
bool InputContext::ActionDetector::InquiryWithDeviceInputs<InputTag::KeyType>
(
	MappedInput const& mappedInput_,
	InputInterface const& inputInterface_,
	std::string const& action_,
	UINT padIndex_
)const;


