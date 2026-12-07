#pragma once

class Nexus;

class AudioContext
{
public:

	struct NexusFieldProof;

	AudioContext(NexusFieldProof proof_);
	~AudioContext();



private:


};

struct AudioContext::NexusFieldProof
{
private:
	friend class Nexus;
	explicit NexusFieldProof() = default;

};


