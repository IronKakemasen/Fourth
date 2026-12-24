#include "PreCompileHeader.h"
#include "InputFrontlineSystems.h"
#include "../InputInterface/InputInterface.h"
#include "InputMappingManager/InputMappingManager.h"
#include "../ActionDetector/ActionDetector.h"
#include "../MappedInput/MappedInput.h"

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

bool InputContext::FrontlineSystems::HasActionActivated(std::string const& action_, UINT padIndex_)const
{
	ActionDetector actionDetector;

	return actionDetector.HasActionActivated(*mappedInput, inputInterface, action_, padIndex_);

}


void InputContext::FrontlineSystems::InitInputMappingManager(std::string const& sceneName_)
{
	inputMappingManager->Init(sceneName_, *mappedInput);
}

void InputContext::FrontlineSystems::Update()
{
	inputMappingManager->Update(*mappedInput);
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

