#pragma once
#include "DebugExecutionAgent.h"

class RenderContext;
class GameObjectContext;
class CameraContext;
class SceneContext;
class FrameContext;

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

struct DebugContext::ExecutionAgent::RelatedMiniWindowProof
{
private:

	friend class SceneContext;
	friend class FrameContext;

	explicit RelatedMiniWindowProof() = default;
};

