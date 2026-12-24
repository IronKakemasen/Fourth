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
	
	//アクション名でマッピングした入力の反応を返す
	bool HasActionActivated(std::string const& action_, UINT padIndex_ = 0)const;
	
	//ゲームパッドのスティックの押し込みを返す
	template<InputTag::Dir dir>
	Vector2 PadStick(UINT padIndex_)const;
	
	//ゲームパッドのトリガーボタンの押し込みを返す
	template<InputTag::Dir dir>
	float PadTrigger(UINT padIndex_)const;

	//InputMappingManagerの初期化
	void InitInputMappingManager(std::string const& sceneName_);

private:

	//編集したマッピング設定をJsonへ書き出す
	void Save();

	//action_でマッピングした入力のまとまりのうち1つでも成立していればtrueを返す
	template<typename InputType>
	bool InquiryWithDeviceInputs(std::string const& action_, UINT padIndex_)const;
	
	//入力を指定された検知方法で判定する
	bool DetectInput(InputTag::KeyType key_, InputTag::InputDetection detection_, UINT padIndex_)const;
	bool DetectInput(InputTag::PadButton button_, InputTag::InputDetection detection_, UINT padIndex_)const;
	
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

