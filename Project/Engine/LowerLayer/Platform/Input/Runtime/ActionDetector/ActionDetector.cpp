#include "PreCompileHeader.h"
#include "ActionDetector.h"
#include "../InputInterface/InputInterface.h"
#include "../MappedInput/MappedInput.h"


using namespace InputTag;

bool InputContext::ActionDetector::HasActionActivated
(
	MappedInput const& mappedInput_,
	InputInterface const& inputInterface_,
	std::string const& action_,
	UINT padIndex_
)const
{
	//そもそもそのアクション作成したのか
	auto const& createdActions = mappedInput_.WatchAllCreatedActions();
	//してなければリターン
	if (std::find(createdActions.begin(), createdActions.end(), action_) == createdActions.end())
		return false;

	//action_と結び付けられてる入力タイプとその入力方法が、実際に入力デバイスではどうなのか
	//InputInterfaceで調べる。入力デバイス問わず一つでもヒットしたら終了
	//まずはキーボードから
	if (InquiryWithDeviceInputs<InputTag::KeyType>(mappedInput_, inputInterface_,action_, padIndex_)) return true;

	//次はゲームパッド
	if (InquiryWithDeviceInputs<InputTag::PadButton>(mappedInput_, inputInterface_,action_, padIndex_)) return true;

	//どの入力デバイスでも検知なし
	return false;
}

template<>
bool InputContext::ActionDetector::InquiryWithDeviceInputs<InputTag::PadButton>
(
	MappedInput const& mappedInput_,
	InputInterface const& inputInterface_,
	std::string const& action_, 
	UINT padIndex_
)const
{
	auto const& actionToInputs = mappedInput_.WatchActionToInputsMap<InputTag::PadButton>();

	auto itr = actionToInputs.find(action_);
	if (itr == actionToInputs.end()) return false;

	//まとまり同士はOR。1つでも成立したら終わり
	//action_{[0](いろんな入力基準),[1](いろんな入力基準)}みたいになってて、
	//0番または１番を満たしてたらおっけいってこと
	for (auto const& inputs : itr->second)
	{
		//中身が空ならスルー
		if (inputs.empty()) continue;

		//全要素がそれぞれの検知基準を同一フレームで満たしたらtrue
		//[0]("A" Press) [1]("B" Release)だったら、両方満たしていたらおっけいってこと
		bool const isSatisfied = std::all_of
		(
			inputs.begin(), inputs.end(),
			[&](auto const& input_)
			{
				return DetectPadInput(inputInterface_ , input_.first, input_.second, padIndex_);
			}
		);

		if (isSatisfied) return true;

	}
	return false;
}

template<>
bool InputContext::ActionDetector::InquiryWithDeviceInputs<InputTag::KeyType>
(
	MappedInput const& mappedInput_,
	InputInterface const& inputInterface_,
	std::string const& action_,
	UINT padIndex_
)const
{
	auto const& actionToInputs = mappedInput_.WatchActionToInputsMap<InputTag::KeyType>();

	auto itr = actionToInputs.find(action_);
	if (itr == actionToInputs.end()) return false;

	//まとまり同士はOR。1つでも成立したら終わり
	//action_{[0](いろんな入力基準),[1](いろんな入力基準)}みたいになってて、
	//0番または１番を満たしてたらおっけいってこと
	for (auto const& inputs : itr->second)
	{
		//中身が空ならスルー
		if (inputs.empty()) continue;

		//全要素がそれぞれの検知基準を同一フレームで満たしたらtrue
		//[0]("A" Press) [1]("B" Release)だったら、両方満たしていたらおっけいってこと
		bool const isSatisfied = std::all_of
		(
			inputs.begin(), inputs.end(),
			[&](auto const& input_)
			{
				return DetectKeyInput(inputInterface_, input_.first, input_.second);
			}
		);

		if (isSatisfied) return true;

	}
	return false;
}

bool InputContext::ActionDetector::DetectKeyInput
(
	InputInterface const& inputInterface_,
	InputTag::KeyType key_,
	InputTag::InputDetection detection_
)const
{
	switch (detection_)
	{
	case InputTag::InputDetection::kTrigger:

		return inputInterface_.DetectKey<InputTag::InputDetection::kTrigger>(key_);

	case InputTag::InputDetection::kPress:

		return inputInterface_.DetectKey<InputTag::InputDetection::kPress>(key_);

	case InputTag::InputDetection::kRelease:

		return inputInterface_.DetectKey<InputTag::InputDetection::kRelease>(key_);

	}

	return false;
}

bool InputContext::ActionDetector::DetectPadInput
(
	InputInterface const& inputInterface_,
	InputTag::PadButton button_,
	InputTag::InputDetection detection_,
	UINT padIndex_
)const
{
	switch (detection_)
	{
	case InputTag::InputDetection::kTrigger:

		return inputInterface_.DetectPad<InputTag::InputDetection::kTrigger>(button_, padIndex_);

	case InputTag::InputDetection::kPress:

		return inputInterface_.DetectPad<InputTag::InputDetection::kPress>(button_, padIndex_);

	case InputTag::InputDetection::kRelease:

		return inputInterface_.DetectPad<InputTag::InputDetection::kRelease>(button_, padIndex_);
	}

	return false;
}