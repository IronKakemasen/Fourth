#include "PreCompileHeader.h"
#include "FrameFSDispatcher.h"
#include "../Runtime/FrontlineSystems/FrameFrontlineSystems.h"

namespace
{
	std::string const fileName = "FrameFSDispatcher.cpp";
}

FrameContext::FSDispatcher::FSDispatcher(NexusFieldProof proof_, FrameController& frameController_)
{
	//シーンの総数をロード
	auto* miyajison = Miyajison::Get();
	UINT numScene = (UINT)miyajison->LoadData<int>("ProjectConfig", { "numScene" });

	simpleFreeList.Resize(numScene, "FrameSys");
	frontlineSystemsContainer.reserve(numScene);

	UINT i{};
	for (;i < numScene;++i)
	{
		frontlineSystemsContainer.emplace_back
		(
			std::make_unique<FrontlineSystems>(proof_, frameController_)
		);
	}

	Logger::Log("Instantiate: FrontlineSystems(" + std::to_string(i) + ")", fileName);

}

FrameContext::FSDispatcher::~FSDispatcher()
{

}

FrameContext::FrontlineSystems* FrameContext::FSDispatcher::Dispatch(AgentKey key_)
{
	return frontlineSystemsContainer[simpleFreeList.Distribute()].get();
}
