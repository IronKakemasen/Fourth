#pragma once
#include "WindowContextToolLender.h"

class SwapChainContext;
class DebugContext;
class InputContext;


struct WindowContext::ToolLender::UsesHWNDLicence
{
private:

	friend class DebugContext;
	friend class SwapChainContext;
	friend class InputContext;

	explicit UsesHWNDLicence() = default;

};

struct WindowContext::ToolLender::UsesHINSTANCELicence
{
private:

	friend class InputContext;

	explicit UsesHINSTANCELicence() = default;

};



