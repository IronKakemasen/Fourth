#pragma once
#include "../LightContext.h"


#include "../../../../../Assets/Shared/StructuredBufferLightData.h"


class LightContext::LightCreator
{
	//ライトのバッファを作成する
	class BufferCreator;

public:

	LightCreator
	(
		NexusFieldProof proof_,
		LightDataBatcher& lightDataBatcher_,
		BufferContextDiplomat& bufferContextDiplomat_
	);

	//CPU用ライトクラスの作成
	template<StructuredBufferLightData::Type type>
	auto CreateLightCPU()
	{
#ifdef _DEBUG

		CheckIsValid<type>();

#endif // _DEBUG

		return std::make_unique<StructuredBufferLightData::LightTypeTraits<type>::LightClassCPU>;
	}
};


