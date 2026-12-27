#include "PreCompileHeader.h"
#include "LightFSDispatcher.h"
#include "../Runtime/FrontlineSystems/LightFrontlineSystems.h"

namespace
{
	std::string const fileName = "LightFSDispatcher.cpp";
}

LightContext::FSDispatcher::FSDispatcher(NexusFieldProof proof_, LightCreator& lightCreator_)
{
	//シーンの総数をロード
	auto* miyajison = Miyajison::Get();
	UINT numScene = (UINT)miyajison->LoadData<int>("ProjectConfig", { "numScene" });
	
	simpleFreeList.Resize(numScene, "LightSys");
	frontlineSystemsContainer.reserve(numScene);
	
	UINT i{};
	for (;i < numScene;++i)
	{
		frontlineSystemsContainer.emplace_back
		(
			std::make_unique<FrontlineSystems>(proof_, lightCreator_)
		);
	}

	Logger::Log("Instantiate: FrontlineSystems(" + std::to_string(i) + ")", fileName);
}

LightContext::FSDispatcher::~FSDispatcher()
{

}

LightContext::FrontlineSystems* LightContext::FSDispatcher::Dispatch(AgentKey key_)
{
	return frontlineSystemsContainer[simpleFreeList.Distribute()].get();
}
