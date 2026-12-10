#include "PreCompileHeader.h"
#include "MappedInput.h"


using namespace InputTag;

InputContext::FrontlineSystems::MappedInput::MappedInput(NexusFieldProof proof_)
{
	
}


bool InputContext::FrontlineSystems::MappedInput::Actions::IsActionExisting(std::string const& actionName_)
{
	return (std::find(actionNames.begin(), actionNames.end(), actionName_) != actionNames.end());
}

void InputContext::FrontlineSystems::MappedInput::Actions::CreateAction(std::string const& actionName_)
{
	//作成済みのアクションだった場合はリターン
	if (IsActionExisting(actionName_))
	{
		Logger::ConsoleLog<Logger::kWarning>(actionName_ + " is Already Existing");
		return;
	}

	actionNames.emplace_back(actionName_);
	Logger::ConsoleLog<Logger::kInfo>("Created Action: " + actionName_);

}

size_t InputContext::FrontlineSystems::MappedInput::Actions::DeleteAction(std::string const& actionName_)
{
	size_t numDeleted = std::erase(actionNames, actionName_);

	if (numDeleted == 0)
	{
		Logger::ConsoleLog<Logger::kWarning>(actionName_ + " was not Existing");
	}
	else
	{
		Logger::ConsoleLog<Logger::kInfo>("Deleted Action: " + actionName_);
	}

	//削除した数を返す
	return numDeleted;
}

void InputContext::FrontlineSystems::MappedInput::CreateAction(std::string const& actionName_)
{
	actions.CreateAction(actionName_);
}

void InputContext::FrontlineSystems::MappedInput::DeleteAction(std::string const& actionName_)
{
	auto numDeleted = actions.DeleteAction(actionName_);

	//actionName_が存在してなくて何も削除していないならリターン
	if (numDeleted == 0) return;

	std::get<MappedAction<PadButton>>(mappedActions).UnMapAll(actionName_);
	std::get<MappedAction<KeyType>>(mappedActions).UnMapAll(actionName_);
}

std::vector<std::string> const& InputContext::FrontlineSystems::MappedInput::WatchAllCreatedActions()const
{
	return actions.actionNames;
}

