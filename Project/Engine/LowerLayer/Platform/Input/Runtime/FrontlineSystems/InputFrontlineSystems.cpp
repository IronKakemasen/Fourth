#include "PreCompileHeader.h"
#include "InputFrontlineSystems.h"
#include "../InputInterface/InputInterface.h"
#include "InputMappingManager/InputMappingManager.h"
#include "MappedInput/MappedInput.h"


using namespace InputTag;

namespace
{
	auto const fileName = "InputFrontlineSystems.cpp";
}

InputContext::FrontlineSystems::FrontlineSystems
(
	NexusFieldProof proof_,
	InputInterface& inputInterface_
) :inputInterface(inputInterface_)
{
	inputMappingManager = std::make_unique<InputMappingManager>(proof_);
	Logger::Log("Instantiate: InputMappingManager", fileName);

	mappedInput = std::make_unique<MappedInput>(proof_);
	Logger::Log("Instantiate: MappedInput", fileName);
}

InputContext::FrontlineSystems::~FrontlineSystems()
{

}

void InputContext::FrontlineSystems::InitInputMappingManager(std::string const& sceneName_)
{
	inputMappingManager->Init(sceneName_, *mappedInput);
}

void InputContext::FrontlineSystems::Update()
{
	inputMappingManager->Update(*mappedInput);
}

std::vector<std::string> const& InputContext::FrontlineSystems::WatchCreatedActions()const
{
	return mappedInput->WatchAllCreatedActions();
}

template<>
InputContext::MappedAction<PadButton>::ActionToInputsMap const&
InputContext::FrontlineSystems::WatchActionToInputsMap<PadButton>()const
{
	return mappedInput->WatchActionToInputsMap<PadButton>();
}

template<>
InputContext::MappedAction<KeyType>::ActionToInputsMap const&
InputContext::FrontlineSystems::WatchActionToInputsMap<KeyType>()const
{
	return mappedInput->WatchActionToInputsMap<KeyType>();
}

template<typename InputType>
bool InputContext::FrontlineSystems::InquiryWithDeviceInputs(std::string const& action_, UINT padIndex_)const
{
	auto const& actionToInputs = WatchActionToInputsMap<InputType>();
	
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
				return DetectInput(input_.first, input_.second, padIndex_);
			}
		);

		if (isSatisfied) return true;

	}
	return false;
}

bool InputContext::FrontlineSystems::HasActionActivated(std::string const& action_, UINT padIndex_)const
{
	//そもそもそのアクション作成したのか
	auto const& createdActions = WatchCreatedActions();
	//してなければリターン
	if (std::find(createdActions.begin(), createdActions.end(), action_) == createdActions.end())
		return false;
	
	//action_と結び付けられてる入力タイプとその入力方法が、実際に入力デバイスではどうなのか
	//InputInterfaceで調べる。入力デバイス問わず一つでもヒットしたら終了
	//まずはキーボードから
	if (InquiryWithDeviceInputs<InputTag::KeyType>(action_, padIndex_)) return true;
	
	//次はゲームパッド
	if (InquiryWithDeviceInputs<InputTag::PadButton>(action_, padIndex_)) return true;
	
	//どの入力デバイスでも検知なし
	return false;
}

bool InputContext::FrontlineSystems::DetectInput
(
	InputTag::KeyType key_,
	InputTag::InputDetection detection_,
	UINT padIndex_
)const
{
	switch (detection_)
	{
	case InputTag::InputDetection::kTrigger:

		return inputInterface.DetectKey<InputTag::InputDetection::kTrigger>(key_);

	case InputTag::InputDetection::kPress:

		return inputInterface.DetectKey<InputTag::InputDetection::kPress>(key_);

	case InputTag::InputDetection::kRelease:

		return inputInterface.DetectKey<InputTag::InputDetection::kRelease>(key_);

	}

	return false;
}

bool InputContext::FrontlineSystems::DetectInput
(
	InputTag::PadButton button_,
	InputTag::InputDetection detection_,
	UINT padIndex_
)const
{
	switch (detection_)
	{
	case InputTag::InputDetection::kTrigger:

		return inputInterface.DetectPad<InputTag::InputDetection::kTrigger>(button_, padIndex_);

	case InputTag::InputDetection::kPress:

		return inputInterface.DetectPad<InputTag::InputDetection::kPress>(button_, padIndex_);

	case InputTag::InputDetection::kRelease:

		return inputInterface.DetectPad<InputTag::InputDetection::kRelease>(button_, padIndex_);
	}

	return false;
}

template<Dir dir>
Vector2 InputContext::FrontlineSystems::PadStick(UINT padIndex_)const
{
	return inputInterface.PadStick<dir>(padIndex_);
}

template<Dir dir>
float InputContext::FrontlineSystems::PadTrigger(UINT padIndex_)const
{
	return inputInterface.PadTrigger<dir>(padIndex_);
}

template
Vector2 InputContext::FrontlineSystems::PadStick<InputTag::Dir::kLeft>(UINT padIndex_)const;
template
Vector2 InputContext::FrontlineSystems::PadStick<InputTag::Dir::kRight>(UINT padIndex_)const;

template
float InputContext::FrontlineSystems::PadTrigger<InputTag::Dir::kLeft>(UINT padIndex_)const;
template
float InputContext::FrontlineSystems::PadTrigger<InputTag::Dir::kRight>(UINT padIndex_)const;

