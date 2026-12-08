#pragma once
#include "../InputFrontlineSystems.h"
#include "../../InputInterface/GamePad/PadButton.h"
#include "../../InputInterface/KeyBoard/KeyType.h"


class InputContext::FrontlineSystems::MappedInput
{
public:

	MappedInput(NexusFieldProof proof_);

	//文字列とキーを結び付ける
	//いつかfor文で回して呼び出しそうな予感があるのでテンプレにはしない
	void MapKeyType(InputTag::KeyType type_, std::string const& actionName_);
	void MapPadButton(InputTag::PadButton type_, std::string const& actionName_);

private:


	//そのボタンに対するアクション名を追加する
	template<InputTag::PadButton buttton>
	void AddAction(std::string const& actionName_)
	{
		buttonToActionsMap[buttton].emplace_back(actionName_);
	}

	//そのキーに対するアクション名を追加する
	template<InputTag::KeyType keyType>
	void AddAction(std::string const& actionName_)
	{
		keyToActionsMap[keyType].emplace_back(actionName_);
	}


	//アクションがどのボタンに対してなのかを格納するため
	std::map<std::string, InputTag::PadButton> actionToButtonMap;
	std::map<std::string, InputTag::KeyType> actionToKeyMap;

	//各ボタンに対してなんのアクションが割り振られているか格納するため
	std::map<InputTag::PadButton, std::vector<std::string>> buttonToActionsMap;
	std::map<InputTag::KeyType, std::vector<std::string>> keyToActionsMap;


};

