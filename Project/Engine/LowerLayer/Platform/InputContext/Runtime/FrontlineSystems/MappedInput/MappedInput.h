#pragma once
#include "../InputFrontlineSystems.h"
#include "../../InputInterface/GamePad/PadButton.h"
#include "../../InputInterface/KeyBoard/KeyType.h"
#include "../../InputInterface/InputDetection.h"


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

	template<typename T>
	struct MappedAction
	{
		//アクションがどのボタンに対してなのかを格納するため
		//１つのアクションに対して複数の入力を登録できる
		//例：ジャンプ→スペースとZ
		std::map<std::string, std::vector<std::pair<T, InputTag::InputDetection>>> actionToInputsMap;
		
		//入力に対してなんのアクションが割り振られているか格納するため
		//一つの入力に対して複数のアクションを登録できる
		//例：スペース→ジャンプと決定
		std::map<std::pair<T, InputTag::InputDetection>,std::vector<std::string>> inputsToActionsMap;

		void MapInput(T type_, InputTag::InputDetection inputDetec_,std::string const& actionName_)
		{
			if (type_ == T::kNone) return;

			//そもそもactionName_が未登録だった場合は別ではじいてるので大丈夫なはず
			auto& dstVec = actionToInputsMap[actionName_];
			auto input = std::make_pair(type_, inputDetec_);

			//そのactionName_に対して該当のボタンを既に登録済みならリターン
			if (std::find(dstVec.begin(), dstVec.end(), input) != dstVec.end()) return;

			//そのactionName_に対してtype_を結びつける
			dstVec.emplace_back(input);

			//そのtype_に対してactionName_を結びつける
			inputsToActionsMap[input].emplace_back(actionName_);
		}

		void UnMapInput(T type_, InputTag::InputDetection inputDetec_ , std::string const& actionName_)
		{
			if (type_ == T::kNone) return;

			auto& dstVec = actionToInputsMap[actionName_];
			auto input = std::make_pair(type_, inputDetec_);

			//該当のキーがなければリターン
			if (std::find(dstVec.begin(), dstVec.end(), input) == dstVec.end()) return;

			//そのactionName_結びついているtype_を除去
			std::erase(dstVec, input);

			//そのタイプに結びついているアクションからactionName_を削除
			std::erase(inputsToActionsMap[input], actionName_);
		}

		//引数のアクション名に結び付いているものを解除する
		void UnMapAll(std::string const& actionName_)
		{
			auto itr = actionToInputsMap.find(actionName_);
			if (itr == actionToInputsMap.end()) return;

			//そのアクションに結びついている入力ごとに、逆引き側からアクション名を外す
			for (auto const& input : itr->second)
			{
				auto inputItr = inputsToActionsMap.find(input);
				if (inputItr == inputsToActionsMap.end()) continue;

				std::erase(inputItr->second, actionName_);

				if (inputItr->second.empty()) inputsToActionsMap.erase(inputItr);
			}

			//順引き側の項目を消す
			actionToInputsMap.erase(itr);
		}
	};

public:

	MappedInput(NexusFieldProof proof_);

	//アクション(文字列)とキーを結び付ける
	//いつかfor文で回して呼び出しそうな予感があるのでテンプレ指定にはしない
	template<typename InputType>
	void MapInput(InputType type_, InputTag::InputDetection inputDetec_, std::string const& actionName_)
	{
		//該当入力インターフェス用のマッピング先を取得
		auto& mappedAction = std::get<MappedAction<InputType>>(mappedActions);

		//そもそも引数のアクションを事前に作成していなかったらリターン
		if (!actions.IsActionExisting(actionName_)) return;

		mappedAction.MapInput(type_ , inputDetec_, actionName_);
	}

	//その解除バージョン
	template<typename InputType>
	void UnMapInput(InputType type_, InputTag::InputDetection inputDetec_, std::string const& actionName_)
	{
		//該当入力インターフェス用のマッピング先を取得
		auto& mappedAction = std::get<MappedAction<InputType>>(mappedActions);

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
		return std::get<MappedAction<InputType>>(mappedActions).actionToInputsMap;
	}

	template<typename InputType>
	auto const& WatchInputsToActionMap()const
	{
		return std::get<MappedAction<InputType>>(mappedActions).inputsToActionsMap;
	}

private:

	//作成したアクション一覧。これは入力形式関係なく、そのシーンに存在するもの
	Actions actions;

	//アクションのマッピング先。対応している入力インターフェース分用意してる
	std::tuple
	<
		MappedAction<InputTag::PadButton>,
		MappedAction<InputTag::KeyType>
	>mappedActions;
		
};




