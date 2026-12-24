#pragma once
#include "InputContextToolLender.h"

class SceneContext;

struct InputContext::ToolLender::UsesInputInterfaceLicence
{
private:

	friend class SceneContext;
	explicit UsesInputInterfaceLicence() = default;
};
