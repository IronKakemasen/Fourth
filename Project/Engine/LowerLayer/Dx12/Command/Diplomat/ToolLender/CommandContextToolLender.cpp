#include "PreCompileHeader.h"
#include "CommandContextToolLender.h"


CommandContext::ToolLender::ToolLender
(
	NexusFieldProof proof_,
	ID3D12CommandQueue& cmdQueue_,
	ID3D12GraphicsCommandList6& cmdList_,
	RenderCmdWrapper& renderCmdWrapper_
)
{
	std::get<ID3D12CommandQueue*>(tools) = &cmdQueue_;
	std::get<RenderCmdWrapper*>(tools) = &renderCmdWrapper_;
	std::get<ID3D12GraphicsCommandList6*>(tools) = &cmdList_;

}