#include "PreCompileHeader.h"
#include "PassDesc.h"

namespace
{
	std::string const fileName = "PassDesc.cpp";
}

using namespace RenderStateComponent;

RenderContext::PassDesc::PassDesc
(
	std::string const& name_,
	std::optional<std::pair<std::string, std::string >> const& ms_psFileName_,
	RenderPassState renderPassState_,
	std::vector<RequiredBufferInfo::ColorBuffer> const& colorBuffersInfo_,
	std::optional<RequiredBufferInfo::DepthStencilBuffer> const& depthStencilBufferInfo_,
	std::vector <std::string> const& referenceBufferNames_,
	std::vector <std::string> const& writeSharingColorBufferNames_,
	std::string const& writeSharingDepthBufferName_
):
	renderPassState(renderPassState_) ,
	colorBuffersInfo(colorBuffersInfo_),
	depthStencilBufferInfo(depthStencilBufferInfo_),
	ms_psFileName(ms_psFileName_),
	referenceBufferNames(referenceBufferNames_), 
	passName(name_),
	writeSharingColorBufferNames(writeSharingColorBufferNames_),
	writeSharingDepthBufferName(writeSharingDepthBufferName_)
{
	//PSOを指定するときに、描画対象のブレンドモードに依存するかどうか判別
	//バッファの中に一つでもkDependsModelがあったらトゥルー
	for (auto const& coloBuf : colorBuffersInfo)
	{
		if (coloBuf.blendMode == BlendMode::kDependsModel)
		{
			isBlendModeKeyDependsOnDst = true;
			return;
		}
	}
	
	if (depthStencilBufferInfo)
	{
		if (depthStencilBufferInfo->blendMode == BlendMode::kDependsModel)
		{
			isBlendModeKeyDependsOnDst = true;
			return;
		}
	}

}

void RenderContext::PassDesc::DebugLog()const
{
#ifdef  _DEBUG

	std::string log;

	log += "----- " + passName + " -----\n";
	log += "< ColorBuffersInfo(size = " + std::to_string(colorBuffersInfo.size()) + ")" + " >\n";
	int cnt{};
	for (auto const& info : colorBuffersInfo)
	{
		log += "Name: " + info.bufferName + " : [" + std::to_string(cnt) + "]\n";
		log += "BufferUnique: " + std::to_string((UINT)info.bufferID) + "\n";
		log += "Format: " + std::to_string((UINT)info.format) + "\n";
		log += "Width x Height: " + std::to_string(info.width) + " x " + std::to_string(info.height) + "\n";
		log += "NumBuffer: " + std::to_string((UINT)info.numBuffer) + "\n";
		log += "BlendMode: " + RenderStateComponent::BlendModeToString(info.blendMode);
		log += "\n\n";
	}

	log += "< DepthStencilBufferInfo >\n";

	if (depthStencilBufferInfo.has_value())
	{
		auto const& info = *depthStencilBufferInfo;

		log += "Name: " + info.bufferName + "\n";
		log += "BufferUnique: " + std::to_string((UINT)info.bufferID) + "\n";
		log += "Format: " + std::to_string((UINT)info.dsvFormat) + "\n";
		log += "Width x Height: " + std::to_string(info.width) + " x " + std::to_string(info.height) + "\n";
		log += "BlendMode: " + RenderStateComponent::BlendModeToString(info.blendMode);
		log += "NumBuffer: " + std::to_string((UINT)info.numBuffer);
		log += "\n\n";
	}
	else
	{
		log += "None";
		log += "\n\n";

	}

	log += "< DepthSettings >";
	if (depthStencilBufferInfo.has_value())
	{
		log += "\nDepthEnable: " + std::to_string((int)renderPassState.depthEnable);
		log += "\nDepthTest: " + RenderPassComponent::DepthTestString(renderPassState.depthTest);
		log += "\nDepthBias: " + std::to_string((int)renderPassState.depthBias);
		log += "\nDepthBiasClamp: " + std::to_string((float)renderPassState.depthBiasClamp);
		log += "\nSlopeScaledDepthBias: " + std::to_string((float)renderPassState.slopeScaledDepthBias);
		log += "\n";
	}
	else
	{
		log += "\nDummy Value has been set\n";
	}

	log += "\n< ReferenceBuffers >\n\n";
	if (referenceBufferNames.size() == 0)
	{
		log += "NONE....\n";
	}
	else
	{
		log += "{ ";
		for (auto const bufferName : referenceBufferNames)
		{
			log += bufferName + " , ";
		}

		log += " }\n";
	}


	Logger::Log(log);

#endif
}