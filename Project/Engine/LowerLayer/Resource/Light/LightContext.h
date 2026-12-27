#pragma once


class Nexus;
class BufferContextDiplomat;
class LightContextDiplomat;

class LightContext
{
	//ライトバッファの作成、ライトの作成
	class LightCreator;
	//ライトデータのバッチングを行う
	class LightDataBatcher;
	//ライトの前線システムをディスパッチする
	class FSDispatcher;


public:

	class FrontlineSystems;
	class ExecutionAgent;

	struct NexusFieldProof;
	struct AgentKey;


	LightContext
	(
		NexusFieldProof proof_,
		BufferContextDiplomat& bufferContextDiplomat_
	);

	~LightContext();

	auto& RefDiplomat() { return *diplomat; }

private:

	std::unique_ptr<LightDataBatcher> lightDataBatcher;
	std::unique_ptr<LightCreator> lightCreator;
	std::unique_ptr<FSDispatcher> fsDispatcher;
	std::unique_ptr<LightContextDiplomat> diplomat;
	
};

struct LightContext::NexusFieldProof
{
private:

	friend class Nexus;
	explicit NexusFieldProof() = default;
};

struct LightContext::AgentKey
{
private:

	friend class ExecutionAgent;
	explicit AgentKey() = default;
};


