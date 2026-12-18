#include "PreCompileHeader.h"
#include "AudioFSDispatcher.h"

#include "../Runtime/FrontlineSystems/AudioFrontlineSystems.h"

namespace
{
	std::string const fileName = "AudioFSDispatcher.cpp";
}

AudioContext::FSDispatcher::FSDispatcher(NexusFieldProof proof_, Audio& audio_)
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
			std::make_unique<FrontlineSystems>(proof_, audio_)
		);
	}

	Logger::Log("Instantiate: FrontlineSystems(" + std::to_string(i) + ")", fileName);

}

AudioContext::FSDispatcher::~FSDispatcher()
{

}

AudioContext::FrontlineSystems* AudioContext::FSDispatcher::Dispatch(AgentKey key_)
{
	return frontlineSystemsContainer[simpleFreeList.Distribute()].get();
}
