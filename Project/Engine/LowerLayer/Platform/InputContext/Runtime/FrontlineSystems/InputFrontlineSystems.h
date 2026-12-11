#pragma once
#include "../../InputContext.h"
#include "../MappedAction/MappedAction.h"


#include "../../../../../Math/Vector/Vector2.h"

class InputContext::FrontlineSystems
{
	//そのシーンのキーのマッピングを担当する
	//ImGuiで操作するので、そこら辺の役割がメインかな
	class InputMappingManager;
	//そのシーンでマッピングするインプットの情報を所持する
	class MappedInput;

public:

	FrontlineSystems
	(
		NexusFieldProof proof_,
		InputInterface& inputInterface_
	);

	~FrontlineSystems();

	void Update();

	//InputInterfaceとMappedInputでアクション名から入力の検知を行うメソッド
	bool HasActionActivated(std::string const& action_, UINT padIndex_ = 0)const;

	//ゲームパッドのスティックの押し込みを返す
	template<InputTag::Dir dir>
	Vector2 PadStick(UINT padIndex_)const;

	//ゲームパッドのトリガーボタンの押し込みを返す
	template<InputTag::Dir dir>
	float PadTrigger(UINT padIndex_)const;


private:

	//アクションとキー入力を照会する
	bool InquiryWithKeyBoard(std::string const& action_)const;
	bool InquiryWithGamePad(std::string const& action_,UINT padIndex_)const;


	//アクションでマッピングした入力群を返す
	template<typename InputType>
	typename MappedAction<InputType>::ActionToInputsMap const& WatchActionToInputsMap()const;

	//作成されたアクションを見る
	std::vector<std::string> const& WatchCreatedActions()const;

	InputInterface& inputInterface;
	std::unique_ptr<InputMappingManager> inputMappingManager;
	std::unique_ptr<MappedInput> mappedInput;

};



template<>
InputContext::MappedAction<InputTag::PadButton>::ActionToInputsMap const& 
InputContext::FrontlineSystems::WatchActionToInputsMap<InputTag::PadButton>()const;
template<>
InputContext::MappedAction<InputTag::KeyType>::ActionToInputsMap const& 
InputContext::FrontlineSystems::WatchActionToInputsMap<InputTag::KeyType>()const;

