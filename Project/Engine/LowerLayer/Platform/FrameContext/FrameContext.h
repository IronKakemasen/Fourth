#pragma once

class Nexus;
class FrameContextDiplomat;


class FrameContext
{
	//フレームレートの制御を行う
	class FrameController;


public:

	//シーンに１つ存在する前線システム群
	class FrontlineSystems;
	//FrontlineSystemsをシーンに割り当てる
	class FrontlineSystemsDispatcher;
	class ExecutionAgent;

	struct NexusFieldProof;
	struct AgentKey;

	FrameContext(NexusFieldProof proof_);
	~FrameContext();

	auto& RefDiplomat() { return *diplomat; }

private:

	std::unique_ptr<FrameController> frameController;
	std::unique_ptr<FrontlineSystemsDispatcher> frontlineSystemsDispatcher;
	std::unique_ptr<FrameContextDiplomat> diplomat;	
};

struct FrameContext::NexusFieldProof
{
private:
	friend class Nexus;
	explicit NexusFieldProof() = default;

};

struct FrameContext::AgentKey
{
private:
	friend class ExecutionAgent;
	explicit AgentKey() = default;

};



