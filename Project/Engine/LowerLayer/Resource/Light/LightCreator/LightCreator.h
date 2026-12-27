#pragma once
#include "../LightContext.h"
#include "../LightStructure/LightBehavior.h"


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
	template<Light::Type type>
	auto CreateLightCPU()
	{
		Light::CheckIsValid<type>();

		return std::make_unique<Light::LightTypeTraits<type>::LightClass>(Local_CreateLicence{});
	}
};


