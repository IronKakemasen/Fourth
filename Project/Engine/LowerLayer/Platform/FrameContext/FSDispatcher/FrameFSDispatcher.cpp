#include "PreCompileHeader.h"
#include "FrameFSDispatcher.h"
#include "../Runtime/FrontlineSystems/FrontlineSystems.h"

namespace
{
	std::string const fileName = "CameraFSDispatcher.cpp";
}

FrameContext::FrontlineSystemsDispatcher::FrontlineSystemsDispatcher(NexusFieldProof proof_, FrameController& frameController_)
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

FrameContext::FrontlineSystemsDispatcher::~FrontlineSystemsDispatcher()
{

}

FrameContext::FrontlineSystems* FrameContext::FrontlineSystemsDispatcher::Dispatch(AgentKey key_)
{
	return frontlineSystemsContainer[simpleFreeList.Distribute()].get();
}
