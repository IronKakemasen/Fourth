#pragma once

class Nexus;
class WindowContextDiplomat;
class InputContextDiplomat;

class InputContext
{
	//FrontlineSystemsをシーンに割り当てる
	class FrontlineSystemsDispatcher;
	//アクションと入力を紐づけるクラス
	template<typename T>
	class MappedAction;

public:

	//入力のインターフェース
	class InputInterface;
	//シーンが1つ所持する入力のインターフェースクラス
	class FrontlineSystems;
	//代行者
	class ExecutionAgent;

	struct NexusFieldProof;
	struct AgentKey;

	InputContext
	(
		NexusFieldProof proof_,
		WindowContextDiplomat& windowContextDiplomat_
	);
	~InputContext();

	auto& RefDiplomat() { return *diplomat; }

private:

	std::unique_ptr<InputInterface> inputInterface;
	std::unique_ptr<InputContextDiplomat> diplomat;
	std::unique_ptr<FrontlineSystemsDispatcher> frontlineSystemsDispatcher;

};

struct InputContext::NexusFieldProof
{
private:
	friend class Nexus;
	explicit NexusFieldProof() = default;

};

struct InputContext::AgentKey
{
private:

	friend class ExecutionAgent;
	explicit AgentKey() = default;

};



