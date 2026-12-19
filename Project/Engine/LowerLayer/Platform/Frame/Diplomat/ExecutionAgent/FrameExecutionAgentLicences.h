#pragma once
#include "FrameExecutionAgent.h"

class SceneContext;

struct FrameContext::ExecutionAgent::SceneContextProof
{
private:

	friend class SceneContext;
	explicit SceneContextProof() = default;
};