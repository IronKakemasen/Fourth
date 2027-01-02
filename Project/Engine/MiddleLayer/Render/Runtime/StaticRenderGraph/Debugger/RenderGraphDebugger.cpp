#include "PreCompileHeader.h"
#include "RenderGraphDebugger.h"
#include "../RenderGraphExecutor/PathOperator/PathOperator.h"




RenderContext::StaticRenderGraph::Debugger::Debugger(NexusFieldProof proof_)
{

}


void RenderContext::StaticRenderGraph::Debugger::Debug
(
	PathOperator& pathOperator_,
	RenderCmdWrapper& renderCmdWrapper_,
	BufferContextDiplomat& bufferContextDiplomat_,
	DebugContextDiplomat& debugContextDiplomat_
)
{
#ifndef NDEBUG

	//ワークスペースウィンドウにツールを展開
	workspaceWindow.ExpandToolsInWindow
	(
		pathOperator_,
		renderCmdWrapper_,
		bufferContextDiplomat_,
		debugContextDiplomat_
	);

#endif
}
