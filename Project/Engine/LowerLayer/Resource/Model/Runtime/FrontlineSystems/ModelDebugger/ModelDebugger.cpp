#include "PreCompileHeader.h"
#include "ModelDebugger.h"

ModelContext::FrontlineSystems::ModelDebugger::ModelDebugger(NexusFieldProof proof_)
{
}

void ModelContext::FrontlineSystems::ModelDebugger::Debug
(
	ModelContainer& modelContainer_,
	DebugContextDiplomat& debugContextDiplomat_
)
{

#ifndef NDEBUG

	hierarchyWindow.RegisterModelName(modelContainer_, debugContextDiplomat_);
	inspectorWindow.ShowModelParamInInspectorWindow(modelContainer_, debugContextDiplomat_);

#endif

}
