#pragma once
#include "../../BufferUploader.h"

class GPUBufferBehavior;


class BufferContext::BufferUploader::BufferAndResourcePicker
{
	friend class BufferContext::BufferUploader;

	static std::tuple<GPUBufferBehavior*, ID3D12Resource*> PickBufferAndResource
	(
		BufferContext::BufferDispatcher* dispatcher_,
		BufferUniqueID id_
	);
};

