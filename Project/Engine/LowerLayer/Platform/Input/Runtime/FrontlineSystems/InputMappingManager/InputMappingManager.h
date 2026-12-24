#pragma once
#include "../InputFrontlineSystems.h"
#include "../../InputInterface/InputDetection.h"
#include "../../MappedInput/ActionInput.h"


class InputContext::FrontlineSystems::InputMappingManager
{
public:

	InputMappingManager(NexusFieldProof proof_);
	
	void Update(MappedInput& mappedInput_);
	//そのシーンで設定されているアクションをジェーソンファイルから読み込む
	void Init(std::string const& sceneName_, MappedInput& mappedInput_);

private:

	//マッピング設定ファイルへの読み書きを行う
	class FileHandler;

	enum InputDeviceType
	{
		kKeyBoard,
		kGamePad,
		kCount
	};

	//選択中のアクションが存在しなくなっていたら選択を解除する
	void ValidateSelectedAction(MappedInput& mappedInput_);
	
	//"CreateAction"タブ: アクションの作成、一覧、削除、選択
	void CreateAction(MappedInput& mappedInput_);
	
	//"MapAction"タブ: 選択中のアクションへの入力の割り当て
	void MapAction(MappedInput& mappedInput_);
	
	//"Actions"タブ: 作成した全アクションの表示。アンマッピング
	void ShowMappedActions(MappedInput& mappedInput_);
	
	std::string const& InputDeviceName(InputDeviceType type_)const;
	
	//入力の名前
	std::string const& InputName(InputTag::KeyType key_)const;
	std::string const& InputName(InputTag::PadButton button_)const;
	
	//入力のまとまりを文字列表記する
	template<typename InputType>
	std::string CompositeLabel(typename ActionInput<InputType>::Inputs const& inputs_)const;
	
	//作成中の入力のまとまりに入力を追加する。同じキーが既にあれば検知方法だけ差し替える
	template<typename InputType>
	void StageInput(typename ActionInput<InputType>::Inputs& staged_, InputType input_)const;
	
	//作成中の入力のまとまりの表示と、確定・破棄ボタン
	template<typename InputType>
	void ShowStagedInputs
	(
		MappedInput& mappedInput_,
		typename ActionInput<InputType>::Inputs& staged_,
		std::string const& idSuffix_
	);

	//そのアクションにマッピングされている入力のまとまりの表示と、アンマッピングボタン
	template<typename InputType>
	void ShowMappedInputs
	(
		MappedInput& mappedInput_,
		std::string const& actionName_,
		typename ActionInput<InputType>::ActionToInputsMap const& actionToInputs_,
		std::string const& idPrefix_
	);

	//作成中の入力のまとまりを破棄する
	void ClearStagedInputs();
		
	//入力デバイスごとの作成中の入力のまとまり
	ActionInput<InputTag::KeyType>::Inputs stagedKeyInputs;
	ActionInput<InputTag::PadButton>::Inputs stagedPadInputs;
	
	//選択した入力デバイス
	InputDeviceType selectedDevice = kKeyBoard;
	
	//選択している入力方法を保存するため
	InputTag::InputDetection selectedDetection = InputTag::InputDetection::kTrigger;
	//作成予定のアクション名を保存するため
	std::string newActionName;
	//選択しているアクション名を保存するため
	std::string selectedActionName;

	//ファイル書き出しのために記録
	std::string sceneName;

	//MapAction（）で使う、キー、ボタンの一覧を1行に並べる数
	static constexpr UINT kNumColumns = 8;	
};

