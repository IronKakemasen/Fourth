#pragma once
#include "../../InputContext.h"
#include "../InputInterface/GamePad/PadButton.h"
#include "../InputInterface/KeyBoard/KeyType.h"
#include "../InputInterface/InputDetection.h"



template<typename T>
class InputContext::MappedAction
{
public:

	using ActionToInputsMap = std::map<std::string, std::vector<std::pair<T, InputTag::InputDetection>>>;
	using InputToActionsMap = std::map<std::pair<T, InputTag::InputDetection>, std::vector<std::string>>;

	MappedAction(NexusFieldProof proof_) {};

	void MapInput(T type_, InputTag::InputDetection inputDetec_, std::string const& actionName_)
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

	void UnMapInput(T type_, InputTag::InputDetection inputDetec_, std::string const& actionName_)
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


	//アクションがどのボタンに対してなのかを格納するため
	//１つのアクションに対して複数の入力を登録できる
	//例：ジャンプ→スペースとZ
	ActionToInputsMap actionToInputsMap;

	//入力に対してなんのアクションが割り振られているか格納するため
	//一つの入力に対して複数のアクションを登録できる
	//例：スペース→ジャンプと決定
	InputToActionsMap inputsToActionsMap;

};
