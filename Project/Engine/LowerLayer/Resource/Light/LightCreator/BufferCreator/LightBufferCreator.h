#pragma once
#include "../LightCreator.h"
#include "../../../../../../Assets/Shared/StructuredBufferLightData.h"


class LightContext::LightCreator::BufferCreator
{
public:

	//ライトのバッファを作成して、そのIDを返す。たぶんライトデータをバッチング処理するクラスが受け取る
	template<typename Type>
	BufferUniqueID CreateBuffer(BufferContextDiplomat& bufferContextDiplomat_);
	
private:

};

template<>
BufferUniqueID LightContext::LightCreator::BufferCreator::CreateBuffer
<StructuredBufferLightData::DirectionalLightGPU>(BufferContextDiplomat& bufferContextDiplomat_);

template<>
BufferUniqueID LightContext::LightCreator::BufferCreator::CreateBuffer
<StructuredBufferLightData::PointLightGPU>(BufferContextDiplomat& bufferContextDiplomat_);
