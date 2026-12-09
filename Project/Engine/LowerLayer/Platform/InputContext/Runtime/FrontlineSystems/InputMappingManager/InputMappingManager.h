#pragma once
#include "../InputFrontlineSystems.h"

class InputContext::FrontlineSystems::InputMappingManager
{
public:

	InputMappingManager(NexusFieldProof proof_);

	void Update(MappedInput& mappedInput_);

private:


	//入力をマッピングするツールを展開する
	void InputMappingEditor(MappedInput& mappedInput_);

};

