#include "PreCompileHeader.h"
#include "GlobalConstantBuffers.h"

//外部
#include "../../../../../Assets/Shared/ConstantBuffers.h"

namespace
{
	auto const fileName = "GlobalConstantBuffers.cpp";
}


BufferContext::GlobalConstantBuffers::GlobalConstantBuffers
(
	NexusFieldProof proof_
){}

void BufferContext::GlobalConstantBuffers::PackRuntimeContainer(NexusFieldProof proof_, AgentKey agentKey_)
{
	//デバッグ用
	std::vector<uint8_t> forChecking{};
	
	//昇順は担保されてるはずだからそのまま詰めてく
	for (auto const& [key, value] : gpuVirtualAddressMap)
	{
		//念のため重複チェック
		ErrorMessageOutput::Assert::DetectError(!std::ranges::contains(forChecking, key), "定数バッファのスロット設定おかしくね？", fileName);
		forChecking.emplace_back(key);

		gpuVirtualAddressVector[0].emplace_back(value.second[0]);
		gpuVirtualAddressVector[1].emplace_back(value.second[1]);
	}

#ifdef _DEBUG

	auto const numActualCBuffers = forChecking.size();
	auto const numRequiredCBuffers = (size_t)ConstantBuffers::ConstantBufferBindSlots::kCount;

	ErrorMessageOutput::Assert::DetectError
	(
		numActualCBuffers == numRequiredCBuffers,
		"定数バッファの生成数が合わない実 " + std::to_string(numActualCBuffers) + " : 必 " + std::to_string(numRequiredCBuffers),
		fileName
	);

	Logger::Log("===== List of cBuffer slots =====", fileName);
	for (auto const& [key, value] : gpuVirtualAddressMap)
	{
		Logger::Log("Slot[" + std::to_string(key) + "]: " + value.first);
	}

#endif // _DEBUG

	gpuVirtualAddressMap.clear();
}


void BufferContext::GlobalConstantBuffers::Import
(
	Local_ImportLicence licence_,
	std::string const& bufferName_,
	const uint8_t bindSlot_,
	DoubleVirtualGPUAddress doubleVirtualGPUAddress_
) 
{
	ErrorMessageOutput::Assert::DetectError
	(
		gpuVirtualAddressMap.find(bindSlot_) == gpuVirtualAddressMap.end(),
		"この定数バッファのスロットは使われているよ",
		fileName
	);

	gpuVirtualAddressMap[bindSlot_] = std::make_pair(bufferName_, doubleVirtualGPUAddress_);
}