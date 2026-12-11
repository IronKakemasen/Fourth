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
):inputInterface(inputInterface_)
{
	inputMappingManager = std::make_unique<InputMappingManager>(proof_);
	Logger::Log("Instantiate: InputMappingManager", fileName);

	mappedInput = std::make_unique<MappedInput>(proof_);
	Logger::Log("Instantiate: MappedInput", fileName);

}

InputContext::FrontlineSystems::~FrontlineSystems()
{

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

bool InputContext::FrontlineSystems::HasActionActivated(std::string const& action_, UINT padIndex_ )const
{
	//そもそもそのアクション作成したのか
	auto const& createdActions = WatchCreatedActions();
	//してなければリターン
	if (std::find(createdActions.begin(), createdActions.end(), action_) == createdActions.end())
		return false;

	//action_と結び付けられてる入力タイプとその入力方法が、実際にどうなのか
	//InputInterfaceで調べる。入力デバイス問わず、一つでもヒットしたらおわり

	//まずはキーボードから
	if (InquiryWithKeyBoard(action_)) return true;

	//次はゲームパッド
	if (InquiryWithGamePad(action_, padIndex_)) return true;

	return false;
}	

bool InputContext::FrontlineSystems::InquiryWithKeyBoard(std::string const& action_)const
{
	auto const& actionToInputs = WatchActionToInputsMap<InputTag::KeyType>();
	auto itrKeyBoard = actionToInputs.find(action_);

	if (itrKeyBoard != actionToInputs.end())
	{
		for (auto const& keyType_detec : itrKeyBoard->second)
		{
			switch (keyType_detec.second)
			{
			case InputTag::InputDetection::kTrigger:

				if (inputInterface.DetectKey<InputTag::InputDetection::kTrigger>(keyType_detec.first))
					return true;

				break;

			case InputTag::InputDetection::kPress:

				if (inputInterface.DetectKey<InputTag::InputDetection::kPress>(keyType_detec.first))
					return true;

				break;

			case InputTag::InputDetection::kRelease:

				if (inputInterface.DetectKey<InputTag::InputDetection::kRelease>(keyType_detec.first))
					return true;

				break;

			}
		}

	}

	return false;
}

bool InputContext::FrontlineSystems::InquiryWithGamePad(std::string const& action_, UINT padIndex_)const
{
	auto const& actionToInputs = WatchActionToInputsMap<InputTag::PadButton>();
	auto itrGamePad = actionToInputs.find(action_);

	if (itrGamePad != actionToInputs.end())
	{
		for (auto const& keyType_detec : itrGamePad->second)
		{
			switch (keyType_detec.second)
			{
			case InputTag::InputDetection::kTrigger:

				if (inputInterface.DetectPad<InputTag::InputDetection::kTrigger>(keyType_detec.first, padIndex_))
				return true;

				break;

			case InputTag::InputDetection::kPress:

				if (inputInterface.DetectPad<InputTag::InputDetection::kPress>(keyType_detec.first, padIndex_))
				return true;

				break;

			case InputTag::InputDetection::kRelease:

				if (inputInterface.DetectPad<InputTag::InputDetection::kRelease>(keyType_detec.first, padIndex_))
				return true;

				break;

			}
		}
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

