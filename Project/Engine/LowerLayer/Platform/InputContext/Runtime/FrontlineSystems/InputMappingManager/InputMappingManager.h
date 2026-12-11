#pragma once
#include "../InputFrontlineSystems.h"
#include "../../InputInterface/InputDetection.h"


class InputContext::FrontlineSystems::InputMappingManager
{
public:

	InputMappingManager(NexusFieldProof proof_);

	void Update(MappedInput& mappedInput_);

private:

	enum InputDeviceType
	{
		kKeyBoard,
		kGamePad,
		kCount
	};


	//選択中のアクションが存在しなくなっていたら、選択を解除する
	void ValidateSelectedAction(MappedInput& mappedInput_);
	//"CreateAction"タブ: アクションの作成、一覧、削除、選択
	void CreateAction(MappedInput& mappedInput_);
	//"MapAction"タブ: 選択中のアクションへの入力の割り当て
	void MapAction(MappedInput& mappedInput_);
	//"Actions"タブ: 作成した全アクションの表示。アンマッピング
	void ShowMappedActions(MappedInput& mappedInput_);

	std::string const& InputDeviceName(InputDeviceType type_)const;

	std::string newActionName;
	std::string selectedAction;
	//選択した入力デバイス
	InputDeviceType selectedDevice = kKeyBoard;
	//InputDetectionの番号
	InputTag::InputDetection selectedDetection = InputTag::InputDetection::kTrigger;

	//MapAction（）で使う、キー、ボタンの一覧を、1行に並べる数
	static constexpr UINT kNumColumns = 8;

};

