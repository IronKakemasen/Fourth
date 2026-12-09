#pragma once
#include "../../InputContext.h"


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


private:

	InputInterface& inputInterface;
	std::unique_ptr<InputMappingManager> inputMappingManager;
	std::unique_ptr<MappedInput> mappedInput;

};

