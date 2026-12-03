#pragma once
#include "DebugExecutionAgent.h"

class RenderContext;
class GameObjectContext;



struct DebugContext::ExecutionAgent::RenderContextProof
{
private:

	friend class RenderContext;
	explicit RenderContextProof() = default;
};

struct DebugContext::ExecutionAgent::InspectorWindowWriterLicence
{
private:

	friend class GameObjectContext;
	explicit InspectorWindowWriterLicence() = default;
};




