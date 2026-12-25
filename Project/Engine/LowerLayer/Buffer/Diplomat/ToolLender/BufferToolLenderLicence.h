#pragma once
#include "BufferToolLender.h"

class ModelContext;
class RenderContext;
class TextureContext;
class CameraContext;
class MaterialContext;
class LightContext;


struct BufferContext::ToolLender::BasicBufferManagementLicence
{
private:

	friend class ModelContext;
	friend class RenderContext;
	friend class TextureContext;
	friend class CameraContext;
	friend class MaterialContext;
	friend class LightContext;

	explicit BasicBufferManagementLicence() = default;
};

struct BufferContext::ToolLender::UsesGlobalConstantBuffersLicence
{
private:

	friend class RenderContext;

	explicit UsesGlobalConstantBuffersLicence() = default;
};



