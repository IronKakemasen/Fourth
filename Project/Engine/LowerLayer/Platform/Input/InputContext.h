#pragma once

class Nexus;
class WindowContextDiplomat;
class InputContextDiplomat;

class InputContext
{
	//FrontlineSystemsをシーンに割り当てる
	class FSDispatcher;
	//アクションと入力を紐づけるクラス
	template<typename T>
	class ActionInput;
	//そのシーンでマッピングするインプットの情報を所持する
	class MappedInput;

public:

	//入力のインターフェース
	class InputInterface;
	//アクション(文字列)でマッピングした入力反応を検知する
	class ActionDetector;


	//シーンが1つ所持する入力のインターフェースクラス
	class FrontlineSystems;
	
	//代行者
	class ExecutionAgent;
	class ToolLender;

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
	std::unique_ptr<FSDispatcher> fsDispatcher;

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



