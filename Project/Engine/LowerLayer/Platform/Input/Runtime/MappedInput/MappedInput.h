#pragma once
#include "ActionInput.h"


class InputContext::MappedInput
{
	struct Actions
	{
		//そのシーンで定義されるアクション一覧
		std::vector<std::string> actionNames;
		//アクション作成
		void CreateAction(std::string const& actionName_);
		size_t DeleteAction(std::string const& actionName_);
		//アクションが存在しているかどうか
		bool IsActionExisting(std::string const& actionName_);
	};

public:

	MappedInput(NexusFieldProof proof_);
	
	//アクション(文字列)と入力のまとまりを結び付ける
	template<typename InputType>
	void MapInput(typename ActionInput<InputType>::Inputs inputs_, std::string const& actionName_)
	{
		//該当入力インターフェスのマッピング先を取得
		auto& actionInput = *std::get<std::unique_ptr<ActionInput<InputType>>>(mappedActions);
		
		//そもそも引数のアクションを事前に作成していなかったらリターン
		if (!actions.IsActionExisting(actionName_)) return;
		
		actionInput.MapInput(std::move(inputs_), actionName_);
	}

	//その解除バージョン
	template<typename InputType>
	void UnMapInput(typename ActionInput<InputType>::Inputs inputs_, std::string const& actionName_)
	{
		//該当入力インターフェスのマッピング先を取得
		auto& actionInput = *std::get<std::unique_ptr<ActionInput<InputType>>>(mappedActions);
		
		//そもそも引数のアクションを事前に作成していなかったらリターン
		if (!actions.IsActionExisting(actionName_)) return;
		
		actionInput.UnMapInput(std::move(inputs_), actionName_);
	}

	//アクションを作成する
	void CreateAction(std::string const& actionName_);
	
	//アクションを削除する。
	//入力インターフェースが増えたら中に追記
	void DeleteAction(std::string const& actionName_);
	
	std::vector<std::string> const& WatchAllCreatedActions()const;
	
	template<typename InputType>
	auto const& WatchActionToInputsMap()const
	{
		return std::get<std::unique_ptr<ActionInput<InputType>>>(mappedActions)->actionToInputsMap;
	}

private:

	//作成したアクション一覧。これは入力形式関係なく、そのシーンに1つ存在するもの
	Actions actions;
	
	//アクションのマッピング先。対応している入力インターフェース分用意してる
	std::tuple
	<
		std::unique_ptr<ActionInput<InputTag::PadButton>>,
		std::unique_ptr<ActionInput<InputTag::KeyType>>
	>mappedActions;
};

