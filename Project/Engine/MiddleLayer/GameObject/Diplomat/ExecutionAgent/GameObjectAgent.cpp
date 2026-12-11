#include "PreCompileHeader.h"
#include "GameObjectAgent.h"
#include "../../ObjFSDispatcher/ObjFSDispatcher.h"
#include "GameObjectAgentLicences.h"


GameObjectContext::ExecutionAgent::ExecutionAgent(NexusFieldProof proof_, FrontlineSystemsDispatcher& frontlineSystemsDispatcher_)
	:frontlineSystemsDispatcher(frontlineSystemsDispatcher_)
{

}

GameObjectContext::FrontlineSystems* GameObjectContext::ExecutionAgent::DispatchFrontlineSystems(SceneContextProof proof_)
{
	return frontlineSystemsDispatcher.Dispatch(AgentKey{});
}
