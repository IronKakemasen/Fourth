#pragma once


class Nexus;
class BufferContextDiplomat;

class LightContext
{
	//ライトバッファの作成、ライトの作成
	class LightCreator;
	//ライトデータのバッチングを行う
	class LightDataBatcher;


public:

	class FrontlineSystems;
	

	struct NexusFieldProof;

	LightContext
	(
		NexusFieldProof proof_,
		BufferContextDiplomat& bufferContextDiplomat_
	);

	~LightContext();

private:

	std::unique_ptr<LightDataBatcher> lightDataBatcher;
	std::unique_ptr<LightCreator> lightCreator;

};


struct LightContext::NexusFieldProof
{
private:

	friend class Nexus;
	explicit NexusFieldProof() = default;
};

