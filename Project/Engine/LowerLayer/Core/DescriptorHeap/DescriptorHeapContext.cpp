#include "DescriptorHeapContext.h"
#include "DescriptorHeapCreator/DescriptorHeapCreator.h"
#include "DescriptorHeapPool/DescriptorHeapPool.h"
#include "ViewCreator/ViewCreator.h"
#include "DescriptorHeapPoolContainer/DescriptorHeapPoolContainer.h"

#include "Diplomat/DescriptorHeapToolLender/DescriptorHeapToolLender.h"
#include "Diplomat/DescriptorHeapContextDiplomat.h"

//外部
#include "../Device/Diplomat/DeviceContextDiplomat.h"
#include "../Device/Diplomat/DeviceContextCommandProvider/DeviceContextCommandProvider.h"
#include "../Device/Diplomat/DeviceContextCommandExecutor/DeviceContextCommandExecutor.h"

namespace
{
	std::string fileName = "DescriptorHeapContext.cpp";
}

using namespace ProjectConfig::Core;

DescriptorHeapContext::DescriptorHeapContext
(
	NexusFieldProof proof_,
	DeviceContextDiplomat& deviceContextDiplomat_
)
{
	Logger::Entry("DescriptorHeapContext: Constructor");

	//各種DescriptorHeapを生成する
	descriptorHeapPoolContainer.reset(new DescriptorHeapPoolContainer(proof_));
	DescriptorHeapCreator descriptorHeapCreator(proof_, *descriptorHeapPoolContainer.get(), deviceContextDiplomat_);

	viewCreator.reset
	(
		new ViewCreator
		(
			proof_,
			*descriptorHeapPoolContainer,
			deviceContextDiplomat_
		)
	);
	Logger::Log("Instantiate: ViewCreator", fileName);


	diplomat.reset
	(
		new DescriptorHeapContextDiplomat
		(
			proof_,
			std::make_unique<ToolLender>(proof_, *viewCreator, *descriptorHeapPoolContainer)
		)
	);
	Logger::Log("Instantiate: ToolLender", fileName);
	Logger::Log("Instantiate: DescriptorHeapContextDiplomat", fileName);


	Logger::End("DescriptorHeapContext: Constructor");
}

DescriptorHeapContext::~DescriptorHeapContext()
{

}
///+///////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///+///////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///+///////////////////////////////////////////////////////////////////////////////////////////////////////////////////
