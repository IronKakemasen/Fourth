#include "PreCompileHeader.h"
#include "SceneCreator.h"
#include "SceneConfigLoder/SceneConfigLoder.h"


//外部
#include "../../../LowerLayer/Resource/Camera/Diplomat/CameraContextDiplomat.h"
#include "../../../LowerLayer/Resource/Camera/Diplomat/ExecutionAgent/CameraContextExecutionAgent.h"
#include "../../../LowerLayer/Resource/Camera/Diplomat/ExecutionAgent/CameraContextAgentLicences.h"

#include "../../../LowerLayer/Resource/Model/Diplomat/ModelContextDiplomat.h"
#include "../../../LowerLayer/Resource/Model/Diplomat/ExecutionAgent/ModelContextExecutionAgent.h"
#include "../../../LowerLayer/Resource/Model/Diplomat/ExecutionAgent/ModelAgentLicences.h"

#include "../../../LowerLayer/Resource/Material/Diplomat/MaterialContextDiplomat.h"
#include "../../../LowerLayer/Resource/Material/Diplomat/ExecutionAgent/MaterialAgentLicences.h"
#include "../../../LowerLayer/Resource/Material/Diplomat/ExecutionAgent/MaterialExecutionAgent.h"

#include "../../../LowerLayer/Resource/Light/Diplomat/LightContextDiplomat.h"
#include "../../../LowerLayer/Resource/Light/Diplomat/ExecutionAgent/LightContextAgentLicences.h"
#include "../../../LowerLayer/Resource/Light/Diplomat/ExecutionAgent/LightContextExecutionAgent.h"

#include "../../../LowerLayer/Platform/Input/Diplomat/InputContextDiplomat.h"
#include "../../../LowerLayer/Platform/Input/Diplomat/ExecutionAgent/InputExecutionAgent.h"
#include "../../../LowerLayer/Platform/Input/Diplomat/ExecutionAgent/InputAgentLicences.h"

#include "../../../LowerLayer/Platform/Frame/Diplomat/FrameContextDiplomat.h"
#include "../../../LowerLayer/Platform/Frame/Diplomat/ExecutionAgent/FrameExecutionAgent.h"
#include "../../../LowerLayer/Platform/Frame/Diplomat/ExecutionAgent/FrameExecutionAgentLicences.h"

#include "../../../LowerLayer/Platform/Audio/Diplomat/AudioContextDiplomat.h"
#include "../../../LowerLayer/Platform/Audio/Diplomat/ExecutionAgent/AudioExecutionAgent.h"
#include "../../../LowerLayer/Platform/Audio/Diplomat/ExecutionAgent/AudioAgentLicences.h"

#include "../../GameObject/Diplomat/GameObjectContextDiplomat.h"
#include "../../GameObject/Diplomat/ExecutionAgent/GameObjectAgent.h"
#include "../../GameObject/Diplomat/ExecutionAgent/GameObjectAgentLicences.h"



std::unique_ptr<SceneBehavior::SceneConfig> SceneContext::SceneCreator::LoadSceneConfig(std::string const& sceneName_)
{
	return SceneConfigLoder::Load(sceneName_);
}

template<>
CameraContext::FrontlineSystems* SceneContext::SceneCreator::ReceiveSystems(CameraContextDiplomat& diplomat_)
{
	auto& agent = diplomat_.Access<CameraContext::ExecutionAgent>();

	return agent.DispatchFrontlineSystems(CameraContext::ExecutionAgent::SceneContextProof{});
}

template<>
ModelContext::FrontlineSystems* SceneContext::SceneCreator::ReceiveSystems(ModelContextDiplomat& diplomat_)
{
	auto& agent = diplomat_.Access<ModelContext::ExecutionAgent>();

	return agent.DispatchFrontSystems(ModelContext::ExecutionAgent::SceneContextProof{});
}

template<>
GameObjectContext::FrontlineSystems* SceneContext::SceneCreator::ReceiveSystems(GameObjectContextDiplomat& diplomat_)
{
	auto& agent = diplomat_.Access<GameObjectContext::ExecutionAgent>();

	return agent.DispatchFrontlineSystems(GameObjectContext::ExecutionAgent::SceneContextProof{});
}

template<>
MaterialContext::FrontlineSystems* SceneContext::SceneCreator::ReceiveSystems(MaterialContextDiplomat& diplomat_)
{
	auto& agent = diplomat_.Access<MaterialContext::ExecutionAgent>();

	return agent.DispatchFrontlineSystems(MaterialContext::ExecutionAgent::SceneContextProof{});
}


template<>
InputContext::FrontlineSystems* SceneContext::SceneCreator::ReceiveSystems(InputContextDiplomat& diplomat_)
{
	auto& agent = diplomat_.Access<InputContext::ExecutionAgent>();

	return agent.DispatchFrontlineSystems(InputContext::ExecutionAgent::SceneContextProof{});
}

template<>
FrameContext::FrontlineSystems* SceneContext::SceneCreator::ReceiveSystems(FrameContextDiplomat& diplomat_)
{
	auto& agent = diplomat_.Access<FrameContext::ExecutionAgent>();

	return agent.DispatchFrontlineSystems(FrameContext::ExecutionAgent::SceneContextProof{});
}

template<>
AudioContext::FrontlineSystems* SceneContext::SceneCreator::ReceiveSystems(AudioContextDiplomat& diplomat_)
{
	auto& agent = diplomat_.Access<AudioContext::ExecutionAgent>();

	return agent.DispatchFrontlineSystems(AudioContext::ExecutionAgent::SceneContextProof{});
}

template<>
LightContext::FrontlineSystems* SceneContext::SceneCreator::ReceiveSystems(LightContextDiplomat& diplomat_)
{
	auto& agent = diplomat_.Access<LightContext::ExecutionAgent>();

	return agent.DispatchFrontlineSystems(LightContext::ExecutionAgent::SceneContextProof{});
}



