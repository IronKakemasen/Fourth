#pragma once
#include "LightContextExecutionAgent.h"

class SceneContext;
class RenderContext;


struct LightContext::ExecutionAgent::SceneContextProof
{
private:
	friend class SceneContext;
	explicit SceneContextProof() = default;
};

struct LightContext::ExecutionAgent::RenderContextProof
{
private:
	friend class RenderContext;
	explicit RenderContextProof() = default;
};

