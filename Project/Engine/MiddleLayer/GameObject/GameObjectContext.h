#pragma once

class Nexus;
class GameObjectContextDiplomat;

class GameObjectContext
{
	//ゲームオブジェクトを作成する
	class GameObjectCreator;
	//ゲームオブジェクトのセットアップを行う
	class GameObjSetupper;
	//FrontlineSystemsをシーンに渡す
	class FrontlineSystemsDispatcher;

public:

	//1シーンが一つ持つ、前線システム群
	class FrontlineSystems;

	struct NexusFieldProof;
	struct AgentKey;

	class ExecutionAgent;

	GameObjectContext(NexusFieldProof proof_);
	~GameObjectContext();

	auto& RefDiplomat() { return *diplomat; }

private:

	std::unique_ptr<GameObjectContextDiplomat> diplomat;
	std::unique_ptr<GameObjectCreator> gameObjectCreator;
	std::unique_ptr<GameObjSetupper> gameObjSetupper;
	std::unique_ptr<FrontlineSystemsDispatcher> frontlineSystemsDispatcher;
};


struct GameObjectContext::NexusFieldProof
{
private:

	friend class Nexus;
	explicit NexusFieldProof() = default;

};

struct GameObjectContext::AgentKey
{
private:

	friend class ExecutionAgent;
	explicit AgentKey() = default;

};



