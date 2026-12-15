#pragma once
#include "DebugExecutionAgent.h"

class RenderContext;
class GameObjectContext;
class CameraContext;
class SceneContext;
class FrameContext;
class AudioContext;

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
	friend class AudioContext;

	explicit InspectorWindowWriterLicence() = default;
};

struct DebugContext::ExecutionAgent::RelatedMiniWindowProof
{
private:

	friend class SceneContext;
	friend class FrameContext;

	explicit RelatedMiniWindowProof() = default;
};

