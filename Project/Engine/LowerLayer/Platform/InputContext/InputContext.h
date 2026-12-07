#pragma once

class Nexus;

class InputContext
{
public:

	struct NexusFieldProof;

	InputContext(NexusFieldProof proof_);
	~InputContext();



private:


};

struct InputContext::NexusFieldProof
{
private:
	friend class Nexus;
	explicit NexusFieldProof() = default;

};


