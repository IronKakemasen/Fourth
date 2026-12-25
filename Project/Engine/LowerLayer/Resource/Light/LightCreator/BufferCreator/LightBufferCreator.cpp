#include "PreCompileHeader.h"
#include "LightBufferCreator.h"



//外部
#include "../../../../Buffer/BufferContextDiplomats.h"

template<>
BufferUniqueID LightContext::LightCreator::BufferCreator::CreateBuffer
<StructuredBufferLightData::DirectionalLightGPU>(BufferContextDiplomat& bufferContextDiplomat_)
{
	//BufferCreatorを借りる
	auto& bufferToolLender = bufferContextDiplomat_.Access<BufferContext::ToolLender>();
	BufferContext::ToolLender::LicenceType<BufferContext::BufferCreator> licence{};
	auto& bufferCreator = bufferToolLender.Lend<BufferContext::BufferCreator>(licence);


	return{};
}

template<>
BufferUniqueID LightContext::LightCreator::BufferCreator::CreateBuffer
<StructuredBufferLightData::PointLightGPU>(BufferContextDiplomat& bufferContextDiplomat_)
{
	return{};

}
