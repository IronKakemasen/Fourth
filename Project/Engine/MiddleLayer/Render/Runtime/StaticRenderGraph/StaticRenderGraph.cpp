#include "PreCompileHeader.h"
#include "StaticRenderGraph.h"
#include "RenderGraphExecutor/PathOperator/PathOperator.h"
#include "RenderGraphExecutor/CommonCmdExecutor/CommonCmdExecutor.h"
#include "RenderGraphExecutor/FinalRenderer/FinalRenderer.h"
#include "Debugger/RenderGraphDebugger.h"

namespace
{
	auto const fileName = "StaticRenderGraph.cpp";
}

RenderContext::StaticRenderGraph::StaticRenderGraph
(
	NexusFieldProof proof_,
	RenderPathAssembler& pathAssembler_,
	RenderPassCreator& renderPassCreator_,
	RenderPassContainer& passContainer_,
	PSO_PoolDispatcher& psoDispatcher_,
	RootSignatureContextDiplomat& rootSignatureContextDiplomat_,
	BufferContextDiplomat& bufferContextDiplomat_,
	ModelContextDiplomat& modelContextDiplomat_,
	PSO_ContextDiplomat& pso_ContextDiplomat_,
	ShaderContextDiplomat& shaderContextDiplomat_
)
{
	Logger::Entry("StaticRenderGraph: Constructor");

	auto buildOutput = Build
	(
		proof_,
		pathAssembler_,
		psoDispatcher_,
		renderPassCreator_,
		passContainer_,
		rootSignatureContextDiplomat_,
		bufferContextDiplomat_,
		modelContextDiplomat_,
		pso_ContextDiplomat_,
		shaderContextDiplomat_
	);

	pathOperator.reset
	(
		new PathOperator
		(
			proof_, 
			buildOutput.pathBuilder.sortedAllPathPtr, 
			psoDispatcher_, 
			buildOutput.passSetUpper.refBufferTagTrace,
			buildOutput.passSetUpper.refBuffersArr,
			buildOutput.passSetUpper.targetFillInRefBufferID
		)
	);

	Logger::Log("Instantiate: PathOperator", fileName);
	
	commonCmdExecutor.reset(new CommonCmdExecutor(proof_, buildOutput.rootSigBuilder.graphicsRootSig));
	Logger::Log("Instantiate: CommonCmdExecutor", fileName);

	finalRenderer = std::make_unique<FinalRenderer>
	(
		proof_,
		buildOutput.pso_Builder.finalRenderingPso,
		buildOutput.passSetUpper.finalColorBufferID
	);
	Logger::Log("Instantiate: FinalRenderer", fileName);

	debugger = std::make_unique<Debugger>(proof_);
	Logger::Log("Instantiate: Debugger", fileName);

	Logger::End("StaticRenderGraph: Constructor");
}

RenderContext::StaticRenderGraph::~StaticRenderGraph()
{

}

