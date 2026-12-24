#pragma once
#include "../../InputContext.h"

class InputContext::ToolLender
{
	template<typename ToolType>
	struct ToolTypeLicence;

	struct UsesInputInterfaceLicence;

public:

	template<typename ToolType>
	using Licence = typename ToolTypeLicence<ToolType>::Licence;

	ToolLender(NexusFieldProof proof_, InputInterface* inputInterface_);

	template<typename ToolType>
	auto& Lend(typename ToolTypeLicence<ToolType>::Licence licence_)
	{
		return *std::get<ToolType*>(tools);
	}

private:

	std::tuple
	<
		InputInterface*
	>tools;
};

template<>
struct InputContext::ToolLender::ToolTypeLicence<InputContext::InputInterface>
{
	using Licence = UsesInputInterfaceLicence;
};
