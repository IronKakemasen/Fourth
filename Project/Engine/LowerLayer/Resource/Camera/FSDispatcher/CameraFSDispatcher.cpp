#include "PreCompileHeader.h"
#include "CameraFSDispatcher.h"
#include "../Runtime/CameraFrontlineSystems.h"


namespace
{
	std::string const fileName = "CameraFSDispatcher.cpp";
}

CameraContext::FSDispatcher::FSDispatcher(NexusFieldProof proof_, CameraCreator& cameraCreator_)
{
	//シーンの総数をロード
	auto* miyajison = Miyajison::Get();
	UINT numScene = (UINT)miyajison->LoadData<int>("ProjectConfig", { "numScene" });

	simpleFreeList.Resize(numScene,"CameraSys");
	frontlineSystemsContainer.reserve(numScene);

	UINT i{};
	for (;i < numScene;++i)
	{
		frontlineSystemsContainer.emplace_back
		(
			std::make_unique<FrontlineSystems>(proof_, cameraCreator_)
		);
	}

	Logger::Log("Instantiate: FrontlineSystems(" + std::to_string(i) + ")", fileName);

}

CameraContext::FSDispatcher::~FSDispatcher()
{

}

CameraContext::FrontlineSystems* CameraContext::FSDispatcher::Dispatch(AgentKey key_)
{
	return frontlineSystemsContainer[simpleFreeList.Distribute()].get();
}

