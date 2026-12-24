#include "PreCompileHeader.h"
#include "InputContextToolLender.h"

InputContext::ToolLender::ToolLender(NexusFieldProof proof_, InputInterface* inputInterface_)
{
	std::get<InputInterface*>(tools) = inputInterface_;

}
