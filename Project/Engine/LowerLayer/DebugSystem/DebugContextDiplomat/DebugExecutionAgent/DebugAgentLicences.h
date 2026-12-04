#pragma once
#include "DebugExecutionAgent.h"

class RenderContext;
class GameObjectContext;
class CameraContext;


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
	friend class CameraContext;

	explicit InspectorWindowWriterLicence() = default;
};




