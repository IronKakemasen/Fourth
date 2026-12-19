#pragma once
#include "../../WindowContext.h"

class WindowContext::ToolLender
{
	template<typename ToolType>
	struct ToolTypeTraits;

	struct UsesHWNDLicence;
	struct UsesHINSTANCELicence;

public:

	template<typename ToolType>
	using LicenceType = typename ToolTypeTraits<ToolType>::Licence;

	ToolLender
	(
		NexusFieldProof proof_,
		HWND& HWND_,
		HINSTANCE& HINSTANCE_
	);

	template<typename ToolType>
	ToolType& Lend(typename ToolTypeTraits<ToolType>::Licence licence_)
	{
		return *std::get<ToolType*>(tools);
	}


private:

	std::tuple<HWND*, HINSTANCE*> tools;
};

template<>
struct WindowContext::ToolLender::ToolTypeTraits<HWND>
{
	using Licence = UsesHWNDLicence;
};

template<>
struct WindowContext::ToolLender::ToolTypeTraits<HINSTANCE>
{
	using Licence = UsesHINSTANCELicence;
};
