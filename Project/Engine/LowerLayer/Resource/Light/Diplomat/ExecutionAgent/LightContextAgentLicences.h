#pragma once
#include "LightContextExecutionAgent.h"
class SceneContext;
struct LightContext::ExecutionAgent::SceneContextProof
{
private:
	friend class SceneContext;
	explicit SceneContextProof() = default;
};
