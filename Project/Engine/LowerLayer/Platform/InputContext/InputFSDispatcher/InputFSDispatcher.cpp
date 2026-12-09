#include "PreCompileHeader.h"
#include "InputFSDispatcher.h"
#include "../Runtime/FrontlineSystems/InputFrontlineSystems.h"


namespace
{
	std::string const fileName = "InputFSDispatcher.cpp";
}

InputContext::FrontlineSystemsDispatcher::FrontlineSystemsDispatcher
(
	NexusFieldProof proof_, 
	InputInterface& inputInterface_
)
{
	//シーンの総数をロード
	auto* miyajison = Miyajison::Get();
	UINT numScene = (UINT)miyajison->LoadData<int>("ProjectConfig", { "numScene" });

	simpleFreeList.Resize(numScene, "InputSys");
	inputFrontlineSystemsContainer.reserve(numScene);

	UINT i{};
	for (;i < numScene;++i)
	{
		inputFrontlineSystemsContainer.emplace_back
		(
			std::make_unique<FrontlineSystems>(proof_, inputInterface_)
		);
	}

	Logger::Log("Instantiate: FrontlineSystems(" + std::to_string(i) + ")", fileName);

}

InputContext::FrontlineSystemsDispatcher::~FrontlineSystemsDispatcher()
{

}

InputContext::FrontlineSystems* InputContext::FrontlineSystemsDispatcher::Dispatch(AgentKey key_)
{
	return inputFrontlineSystemsContainer[simpleFreeList.Distribute()].get();
}

