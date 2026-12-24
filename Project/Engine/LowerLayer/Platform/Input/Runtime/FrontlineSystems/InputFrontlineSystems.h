#pragma once
#include "../../InputContext.h"
#include "../../../../../Math/Vector/Vector2.h"

#include "../InputInterface/GamePad/PadButton.h"



class InputContext::FrontlineSystems
{
	//そのシーンのキーのマッピングを担当する
	//ImGuiで操作するので、そこら辺の役割がメインかな
	class InputMappingManager;

public:
	
	FrontlineSystems
	(
		NexusFieldProof proof_,
		InputInterface& inputInterface_
	);
	
	~FrontlineSystems();
	
	void Update();
	
	//ゲームパッドのスティックの押し込みを返す
	template<InputTag::Dir dir>
	Vector2 PadStick(UINT padIndex_)const;
	
	//ゲームパッドのトリガーボタンの押し込みを返す
	template<InputTag::Dir dir>
	float PadTrigger(UINT padIndex_)const;

	//アクション名でマッピングした入力の反応を返す
	bool HasActionActivated(std::string const& action_, UINT padIndex_ = 0)const;

	//InputMappingManagerの初期化
	void InitInputMappingManager(std::string const& sceneName_);

private:
	
	std::unique_ptr<InputMappingManager> inputMappingManager;
	std::unique_ptr<MappedInput> mappedInput;

	InputInterface& inputInterface;

};


