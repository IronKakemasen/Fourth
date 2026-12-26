#pragma once
#include "BufferContextCmdProvider.h"

class ModelContext;
class TextureContext;
class RenderContext;
class CameraContext;
class MaterialContext;
class LightContext;

struct BufferContext::CmdProvider::UsesCBufferCreatorLicence
{
private:

	friend class ModelContext;
	friend class TextureContext;
	friend class RenderContext;
	friend class CameraContext;
	friend class MaterialContext;
	friend class LightContext;

	explicit UsesCBufferCreatorLicence() = default;
};


