#include "PreCompileHeader.h"
#include "GameObjectContext.h"
#include "GameObjectCreator/GameObjectCreator.h"
#include "GameObjSetupper/GameObjSetupper.h"
#include "ObjFSDispatcher/ObjFSDispatcher.h"
#include "Diplomat/ExecutionAgent/GameObjectAgent.h"
#include "Diplomat/GameObjectContextDiplomat.h"	

namespace
{
	std::string const fileName = "GameObjectContext.cpp";
}

GameObjectContext::GameObjectContext(NexusFieldProof proof_)
{
	Logger::Entry("GameObjectContext: Constructor");

	gameObjectCreator = std::make_unique<GameObjectCreator>(proof_);
	Logger::Log("Instantiate: GameObjectCreator", fileName);

	gameObjSetupper = std::make_unique<GameObjSetupper>(proof_);
	Logger::Log("Instantiate: GameObjSetupper", fileName);

	frontlineSystemsDispatcher = std::make_unique<FrontlineSystemsDispatcher>(proof_,*gameObjectCreator,*gameObjSetupper);
	Logger::Log("Instantiate: ObjFSDispatcher", fileName);

	diplomat = std::make_unique<GameObjectContextDiplomat>
	(
		proof_,
		std::make_unique<ExecutionAgent>(proof_, *frontlineSystemsDispatcher)
	);
	Logger::Log("Instantiate: GameObjectContextDiplomat", fileName);
	Logger::Log("Instantiate: ExecutionAgent", fileName);


	Logger::End("GameObjectContext: Constructor");

}


GameObjectContext::~GameObjectContext()
{

}
