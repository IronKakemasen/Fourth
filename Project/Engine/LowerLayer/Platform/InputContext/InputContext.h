#pragma once

class Nexus;
class WindowContextDiplomat;


class InputContext
{
public:

	//入力のインターフェース
	class InputInterface;

	struct NexusFieldProof;

	InputContext
	(
		NexusFieldProof proof_,
		WindowContextDiplomat& windowContextDiplomat_
	);
	~InputContext();


private:

	std::unique_ptr<InputInterface> inputInterface;

};

struct InputContext::NexusFieldProof
{
private:
	friend class Nexus;
	explicit NexusFieldProof() = default;

};


