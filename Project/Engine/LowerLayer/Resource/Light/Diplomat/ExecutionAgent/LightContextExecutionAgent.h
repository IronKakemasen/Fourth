#pragma once
#include "../../LightContext.h"
#include "../../LightStructure/AllLightsFwd.h"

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
		TupleLightsConstRef const& tupleLights_,
		UINT const frameIndex_,
		BufferContextDiplomat& bufferContextDiplomat_
	);

private:

	FSDispatcher& fsDispatcher;
	LightDataBatcher& lightDataBatcher;

};
