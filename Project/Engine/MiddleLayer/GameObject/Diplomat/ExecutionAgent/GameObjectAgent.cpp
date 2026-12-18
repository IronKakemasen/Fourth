#include "PreCompileHeader.h"
#include "GameObjectAgent.h"
#include "../../FSDispatcher/ObjFSDispatcher.h"
#include "GameObjectAgentLicences.h"


GameObjectContext::ExecutionAgent::ExecutionAgent(NexusFieldProof proof_, FSDispatcher& fsDispatcher_)
	:fsDispatcher(fsDispatcher_)
{

}

GameObjectContext::FrontlineSystems* GameObjectContext::ExecutionAgent::DispatchFrontlineSystems(SceneContextProof proof_)
{
	return fsDispatcher.Dispatch(AgentKey{});
}
