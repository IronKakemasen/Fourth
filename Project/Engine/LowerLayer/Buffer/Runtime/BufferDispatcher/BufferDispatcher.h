#pragma once
#include "../../BufferPoolSet/BufferPoolSet.h"
#include "../../BufferDefinition/BufferTraits.h"
#include "ClosedHashMap/ClosedHashMap.h" 

class GPUBufferBehavior;

class BufferContext::BufferDispatcher
{
public:

	BufferDispatcher
	(
		NexusFieldProof proof_,
		BufferPoolSet* bufferPoolSet_
	);

	///ユニークIDをもとに目的のバッファを倉庫から渡します
	[[nodiscard]] GPUBufferBehavior* Dispatch(BufferUniqueID bufferID_)
	{
		auto idToType_location = bufferPoolSet->bufferLocationClosedHashedMap->FindValueFast(bufferID_);

		BufferTraits::RegisterType dstRegisterType = idToType_location.first;
		uint32_t dstPoolIndex = idToType_location.second;

		return (*bufferPoolSet->ContainerTable(dstRegisterType))[dstPoolIndex].get();
	}

private:

	///倉庫
	BufferPoolSet* bufferPoolSet;
};
