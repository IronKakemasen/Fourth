#include "PreCompileHeader.h"
#include "LightDebugger.h"


LightContext::FrontlineSystems::LightDebugger::LightDebugger(NexusFieldProof proof_)
{

}

void LightContext::FrontlineSystems::LightDebugger::Debug
(
	LightContainer& lightContainer_,
	DebugContextDiplomat& debugContextDiplomat_
)
{

#ifndef NDEBUG

	hierarchyWindow.RegisterLightName(lightContainer_, debugContextDiplomat_);
	inspectorWindow.ShowLightParamInInspectorWindow(lightContainer_, debugContextDiplomat_);

#endif

}
