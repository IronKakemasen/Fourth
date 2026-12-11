#pragma once
#include "../InputFrontlineSystems.h"


class InputContext::FrontlineSystems::MappedInput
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

	//アクション(文字列)とキーを結び付ける
	//いつかfor文で回して呼び出しそうな予感があるのでテンプレ指定にはしない
	template<typename InputType>
	void MapInput(InputType type_, InputTag::InputDetection inputDetec_, std::string const& actionName_)
	{
		//該当入力インターフェス用のマッピング先を取得
		auto& mappedAction = 
			*std::get<std::unique_ptr<MappedAction<InputType>>>(mappedActions);

		//そもそも引数のアクションを事前に作成していなかったらリターン
		if (!actions.IsActionExisting(actionName_)) return;

		mappedAction.MapInput(type_ , inputDetec_, actionName_);
	}

	//その解除バージョン
	template<typename InputType>
	void UnMapInput(InputType type_, InputTag::InputDetection inputDetec_, std::string const& actionName_)
	{
		//該当入力インターフェス用のマッピング先を取得
		auto& mappedAction = 
			*std::get<std::unique_ptr<MappedAction<InputType>>>(mappedActions);

		//そもそも引数のアクションを事前に作成していなかったらリターン
		if (!actions.IsActionExisting(actionName_)) return;

		mappedAction.UnMapInput(type_, inputDetec_,actionName_);
	}

	//アクションを作成する
	void CreateAction(std::string const& actionName_);
	//アクションを削除する。削除したら、あおのアクション名でマッピングしているやつ全部解除せな
	//だから、入力インターフェース増えたらこの関数の中身に足さなあかん
	void DeleteAction(std::string const& actionName_);

	std::vector<std::string> const& WatchAllCreatedActions()const;

	template<typename InputType>
	auto const& WatchActionToInputsMap()const
	{
		return std::get<std::unique_ptr<MappedAction<InputType>>>(mappedActions)->actionToInputsMap;
	}

	template<typename InputType>
	auto const& WatchInputsToActionMap()const
	{
		return std::get<std::unique_ptr<MappedAction<InputType>>>(mappedActions)->inputsToActionsMap;
	}

private:

	//作成したアクション一覧。これは入力形式関係なく、そのシーンに存在するもの
	Actions actions;

	//アクションのマッピング先。対応している入力インターフェース分用意してる
	std::tuple
	<
		std::unique_ptr<MappedAction<InputTag::PadButton>>,
		std::unique_ptr<MappedAction<InputTag::KeyType>>
	>mappedActions;
		
};




