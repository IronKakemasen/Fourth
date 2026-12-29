#pragma once
#include "../../Runtime/FrontlineSystems/LightContainer/LightContainer.h"


class LightContext::ExecutionAgent
{

public:
	
	struct SceneContextProof;
	struct RenderContextProof;

	ExecutionAgent
	(
		NexusFieldProof proof_,
		FSDispatcher& fsDispatcher_,
		LightDataBatcher& lightDataBatcher_
	);
	
	//シーンにライトのシステムを渡す
	FrontlineSystems* DispatchFrontlineSystems(SceneContextProof proof_);
	
	//ライトデータのバッチングを行う
	void BatchLightData
	(
		SceneContextProof proof_,
		FrontlineSystems::LightContainer::ContainersConstRef const& containers_,
		UINT const frameIndex_,
		BufferContextDiplomat& bufferContextDiplomat_
	);

	//各種ライトのアクティブ数を見る
	std::array<UINT, (UINT)Light::Type::kCount> WatchNumLightsAreActivate
	(
		RenderContextProof proof_
	)const;


private:

	FSDispatcher& fsDispatcher;
	LightDataBatcher& lightDataBatcher;

};
