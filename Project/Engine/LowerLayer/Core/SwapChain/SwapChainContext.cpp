#include "SwapChainContext.h"
#include "SwapChainBuffer/SwapChainBuffer.h"
#include "Presenter/Presenter.h"
#include "SwapChainContextBuilder/SwapChainContextBuilder.h"
#include "Diplomat/SwapChainContextDiplomat.h"
#include "Diplomat/SwapChainContextToolLender/SwapChainContextToolLender.h"
#include "Diplomat/SwapChainExecutionAgent/SwapChainExecutionAgent.h"


using namespace ProjectConfig::Render;


namespace
{
	std::string fileName = "SwapChainContext.cpp";
}

SwapChainContext::SwapChainContext
(
	NexusFieldProof proof_,
	DescriptorHeapContextDiplomat& descriptorheapContextDiplomat_,
	CommandContextDiplomat& commandContextDiplomat_,
	DeviceContextDiplomat& deviceContextDiplomat_,
	WindowContextDiplomat& windowContextDiplomat_
)
{
	Logger::Entry("SwapChainContext: Constructor");

	std::tie(swapChainBuffer, swapChain) = Builder::Build
	(
		proof_,
		descriptorheapContextDiplomat_,
		commandContextDiplomat_,
		deviceContextDiplomat_,
		windowContextDiplomat_
	);


	presenter.reset(new Presenter(swapChain.Get()));
	Logger::Log("Instantiate: Presenter", fileName);

	diplomat = std::make_unique<SwapChainContextDiplomat>
	(
		proof_,
		std::make_unique<ToolLender>(proof_, swapChainBuffer.get()),
		std::make_unique<ExecutionAgent>(proof_, *presenter)

	);
	Logger::Log("Instantiate: SwapChainContextDiplomat", fileName);
	Logger::Log("Instantiate: ToolLender", fileName);
	Logger::Log("Instantiate: ExecutionAgent", fileName);


	Logger::End("SwapChainContext: Constructor");
}

SwapChainContext::~SwapChainContext()
{

}
///+///////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///+///////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///+///////////////////////////////////////////////////////////////////////////////////////////////////////////////////
