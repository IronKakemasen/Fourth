#include "PreCompileHeader.h"
#include "MappedInput.h"


using namespace InputTag;

InputContext::FrontlineSystems::MappedInput::MappedInput(NexusFieldProof proof_)
{
	
}


void InputContext::FrontlineSystems::MappedInput::MapKeyType(KeyType type_, std::string const& actionName_)
{
	actionToKeyMap[actionName_] = type_;
	Logger::ConsoleLog<Logger::kInfo>("Mapped " + actionName_ + "To" + KeyNameTable(type_) + " Key");
}

void InputContext::FrontlineSystems::MappedInput::MapPadButton(PadButton type_, std::string const& actionName_)
{
	actionToButtonMap[actionName_] = type_;
	Logger::ConsoleLog<Logger::kInfo>("Mapped " + actionName_ + "To" + PadButtonNameTable(type_) + " Button");
}


std::map<std::string, InputTag::PadButton> actionToButtonMap;
std::map<std::string, InputTag::KeyType> actionToKeyMap;

//各ボタンに対してなんのアクションが割り振られているか格納するため
std::map<InputTag::PadButton, std::vector<std::string>> buttonToActionsMap;
std::map<InputTag::KeyType, std::vector<std::string>> keyToActionsMap;
