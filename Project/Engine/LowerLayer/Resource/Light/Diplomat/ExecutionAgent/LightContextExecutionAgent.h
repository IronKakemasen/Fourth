#pragma once
#include "../../Runtime/FrontlineSystems/LightContainer/LightContainer.h"


class LightContext::ExecutionAgent
{

public:
	
	struct SceneContextProof;
	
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

private:

	FSDispatcher& fsDispatcher;
	LightDataBatcher& lightDataBatcher;

};
