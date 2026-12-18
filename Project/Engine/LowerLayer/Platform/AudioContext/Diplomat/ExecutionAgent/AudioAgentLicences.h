#pragma once
#include "AudioExecutionAgent.h"

class SceneContext;

struct AudioContext::ExecutionAgent::SceneContextProof
{
private:

	friend class SceneContext;
	explicit SceneContextProof() = default;
};