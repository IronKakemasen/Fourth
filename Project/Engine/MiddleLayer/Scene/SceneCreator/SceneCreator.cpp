#include "PreCompileHeader.h"
#include "SceneCreator.h"
#include "SceneConfigLoder/SceneConfigLoder.h"


//外部
#include "../../../LowerLayer/Resource/Camera/Diplomat/CameraContextDiplomat.h"
#include "../../../LowerLayer/Resource/Camera/Diplomat/CameraContextExecutionAgent/CameraContextExecutionAgent.h"
#include "../../../LowerLayer/Resource/Camera/Diplomat/CameraContextExecutionAgent/CameraContextAgentLicences.h"

#include "../../../LowerLayer/Resource/Model/Diplomat/ModelContextDiplomat.h"
#include "../../../LowerLayer/Resource/Model/Diplomat/ModelContextExecutionAgent/ModelContextExecutionAgent.h"
#include "../../../LowerLayer/Resource/Model/Diplomat/ModelContextExecutionAgent/ModelAgentLicences.h"

#include "../../GameObject/Diplomat/GameObjectContextDiplomat.h"
#include "../../GameObject/Diplomat/GameObjectAgent/GameObjectAgent.h"
#include "../../GameObject/Diplomat/GameObjectAgent/GameObjectAgentLicences.h"

#include "../../../LowerLayer/Resource/Material/Diplomat/MaterialContextDiplomat.h"
#include "../../../LowerLayer/Resource/Material/Diplomat/MaterialExecutionAgent/MaterialAgentLicences.h"
#include "../../../LowerLayer/Resource/Material/Diplomat/MaterialExecutionAgent/MaterialExecutionAgent.h"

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


