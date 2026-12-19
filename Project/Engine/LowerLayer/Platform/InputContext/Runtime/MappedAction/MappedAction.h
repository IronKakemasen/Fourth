#pragma once
#include "../../InputContext.h"
#include "../InputInterface/GamePad/PadButton.h"
#include "../InputInterface/KeyBoard/KeyType.h"
#include "../InputInterface/InputDetection.h"


template<typename T>
class InputContext::MappedAction
{
public:

	//入力1つ分。キー(ボタン)とその検知方法
	using Input = std::pair<T, InputTag::InputDetection>;
	//入力のまとまり
	using Inputs = std::vector<Input>;
	using ActionToInputsMap = std::map<std::string, std::vector<Inputs>>;

	MappedAction(NexusFieldProof proof_) {};

	//アクションに同時押しのまとまりを結びつける
	void MapInput(Inputs inputs_, std::string const& actionName_)
	{
		if (!Normalize(inputs_)) return;
		
		//そもそもactionName_が未登録だった場合は別ではじいてるので大丈夫なはず
		auto& inputs = actionToInputsMap[actionName_];
		
		//登録済みならリターン
		if (std::find(inputs.begin(), inputs.end(), inputs_) != inputs.end()) return;
		
		inputs.emplace_back(std::move(inputs_));
	}

	//その解除バージョン
	void UnMapInput(Inputs inputs_, std::string const& actionName_)
	{
		if (!Normalize(inputs_)) return;

		auto it = actionToInputsMap.find(actionName_);
		if (it == actionToInputsMap.end()) return;
		
		//同じまとまりを除去
		std::erase(it->second, inputs_);
		
		//まとまりが1つも無くなったらアクションの項目ごと消す
		if (it->second.empty()) actionToInputsMap.erase(it);
	}

	//引数のアクション名に結び付いているものを解除する
	void UnMapAll(std::string const& actionName_)
	{
		actionToInputsMap.erase(actionName_);
	}

	//アクションがどの入力に対してなのかを格納するため
	//１つのアクションに対して複数のまとまりを登録できる
	//ジャンプ → スペースとZ、Shift + Z みたいな
	ActionToInputsMap actionToInputsMap;

private:

	//まとまりを比較できる形に整える。不正なまとまりならfalse
	bool Normalize(Inputs& inputs_)
	{
		//空のANDは常に成立してしまうのでfalse
		if (inputs_.empty()) return false;

		//kNoneもはじく
		for (auto const& input : inputs_)
		{
			if (input.first == T::kNone) return false;
		}

		//並び順が違うだけの同じまとまり(Shift+Aと A+Shift)を同一視したいのでキー順に並べる
		std::sort(inputs_.begin(), inputs_.end());
		
		return true;
	}
};
