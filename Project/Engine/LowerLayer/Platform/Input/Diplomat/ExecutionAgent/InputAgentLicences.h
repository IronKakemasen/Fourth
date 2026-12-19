#pragma once
#include "InputExecutionAgent.h"

class SceneContext;

struct InputContext::ExecutionAgent::SceneContextProof
{
private:

	friend class SceneContext;
	explicit SceneContextProof() = default;

};