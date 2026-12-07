#pragma once

class Nexus;

class FrameContext
{
public:

	struct NexusFieldProof;

	FrameContext(NexusFieldProof proof_);
	~FrameContext();





private:


};

struct FrameContext::NexusFieldProof
{
private:
	friend class Nexus;
	explicit NexusFieldProof() = default;

};


