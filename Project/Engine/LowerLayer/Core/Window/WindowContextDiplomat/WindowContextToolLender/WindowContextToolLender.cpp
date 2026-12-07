#include "PreCompileHeader.h"
#include "WindowContextToolLender.h"


WindowContext::ToolLender::ToolLender
(
	NexusFieldProof proof_,
	HWND& HWND_,
	HINSTANCE& HINSTANCE_
)
{
	std::get<HWND*>(tools) = &HWND_;
	std::get<HINSTANCE*>(tools) = &HINSTANCE_;

}
