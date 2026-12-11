#pragma once

class Nexus;
class FrameContextDiplomat;


class FrameContext
{
	class FrameController;


public:

	class FrontlineSystems;
	class FSDispatcher;
	class ExecutionAgent;

	struct NexusFieldProof;
	struct AgentKey;

	FrameContext(NexusFieldProof proof_);
	~FrameContext();

	auto& RefDiplomat() { return *diplomat; }

private:

	std::unique_ptr<FrameController> frameController;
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



