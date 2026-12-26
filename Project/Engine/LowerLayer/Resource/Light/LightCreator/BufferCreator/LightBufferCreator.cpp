#include "PreCompileHeader.h"
#include "LightBufferCreator.h"



//外部
#include "../../../../Buffer/BufferContextDiplomats.h"
#include "../../../../Buffer/BufferCreateTools/BufferCreator.h"
#include "../../../../Buffer/BufferDefinition/AllBufferDescsInclude.h"
#include "../../../../Buffer/BufferDefinition/AllBuffersInclude.h"

#include "../../../../../../Assets/Shared/ConstantBuffers.h"


using namespace StructuredBufferLightData;
using namespace ProjectConfig::Render;
using namespace ConstantBuffers;

LightContext::LightCreator::BufferCreator::Output LightContext::LightCreator::BufferCreator::Create
(
	BufferContextDiplomat& bufferContextDiplomat_
)
{
	Output output;

	//ライト配列バッファの配列
	LightArrBufArr lightArrBufArr;

	//まずはライト配列のバッファを作成する
	lightArrBufArr[(UINT)Type::kDirectionalLight] = CreateLightArrBuffer<Type::kDirectionalLight>(bufferContextDiplomat_);
	output.lightBufIDArr[(UINT)Type::kDirectionalLight] = lightArrBufArr[(UINT)Type::kDirectionalLight].first;

	lightArrBufArr[(UINT)Type::kPointLight] = CreateLightArrBuffer<Type::kPointLight>(bufferContextDiplomat_);
	output.lightBufIDArr[(UINT)Type::kPointLight] = lightArrBufArr[(UINT)Type::kPointLight].first;

	//次に、それらライト配列バッファのSrvHeapIndex群のバッファを作成する
	auto* lightSrvIndicesBuf = CreateLightSrvIndicesBuf(lightArrBufArr, bufferContextDiplomat_);

	//最後にlightSrvIndicesBufのSrvHeapIndexを記録する定数バッファを作成
	CreateLightSrvIndicesBufSrv_CBuffer(lightSrvIndicesBuf, bufferContextDiplomat_);

	Logger::Log("Created Light Buffers", "LightBufferCreator.cpp");

	return output;
}

UploadStructuredBuffer* LightContext::LightCreator::BufferCreator::CreateLightSrvIndicesBuf
(
	LightArrBufArr const& lightArrBufArr_,
	BufferContextDiplomat& bufferContextDiplomat_
)
{
	//BufferCreatorを借りる
	auto& bufferToolLender = bufferContextDiplomat_.Access<BufferContext::ToolLender>();
	BufferContext::ToolLender::LicenceType<BufferContext::BufferCreator> licence{};
	auto& bufferCreator = bufferToolLender.Lend<BufferContext::BufferCreator>(licence);

	//各種ライト配列バッファのSrvHeapIndexの入れ物
	LightSrvIndices lightSrvIndices[(UINT)NumBuffer::kDoubleBuffer];
	//そこにライト配列バッファのsrvHeapIndexを入れていく(ダブルバッファ分)
	for (UINT i{};i < (UINT)NumBuffer::kDoubleBuffer;++i)
	{
		auto* firstPtr = &lightSrvIndices[i].dirLightArrSrv;

		UINT cnt{};
		for (auto const& id_buf : lightArrBufArr_)
		{
			*(firstPtr + cnt++) = id_buf.second->OutProperSRVHeapIndex(i);
		}
	}

	//LightSrvIndicesのUploadStructuredBUfferを作成
	UploadStructuredBufferDescription desc
	(
		(UINT)sizeof(LightSrvIndices),
		1,
		0
	);

	auto id_buffer = bufferCreator.CreateWithBuffer(desc, "LightSrvIndices");
	//lightSrvIndicesを書き込む
	for (UINT i{};i < (UINT)NumBuffer::kDoubleBuffer;++i)
	{
		id_buffer.second->Write(i, lightSrvIndices[i]);
	}

	return id_buffer.second;
}

void LightContext::LightCreator::BufferCreator::CreateLightSrvIndicesBufSrv_CBuffer
(
	UploadStructuredBuffer* lightSrvIndicesBuf_,
	BufferContextDiplomat& bufferContextDiplomat_
)
{
	//定数バッファ作成コマンドを借りる
	auto& cmdProvider = bufferContextDiplomat_.Access<BufferContext::CmdProvider>();
	BufferContext::CmdProvider::LicenceType<BufferContextCmds::CreateCBufferCmd> licenceCmd{};
	auto cmdCreateConstantBuf = cmdProvider.Provide<BufferContextCmds::CreateCBufferCmd>(licenceCmd);

	//lightSrvIndicesBuf_のSrvHeapIndexを記録する定数バッファを作成
	auto id_buffer = cmdCreateConstantBuf
	(
		"LightSrvIndices",
		(UINT)sizeof(LightSrvIndices),
		(UINT)ConstantBufferBindSlots::kLightArrBufSrvIndicesSrvIndex
	);

	//書き込む
	for (UINT i{};i < (UINT)NumBuffer::kDoubleBuffer;++i)
	{
		id_buffer.second->Write
		(
			i,
			lightSrvIndicesBuf_->OutProperSRVHeapIndex(i)
		);
	}

}

template<StructuredBufferLightData::Type type>
LightContext::LightCreator::BufferCreator::LightArrBuf LightContext::LightCreator::BufferCreator::CreateLightArrBuffer
(
	BufferContextDiplomat& bufferContextDiplomat_
)
{
	//BufferCreatorを借りる
	auto& bufferToolLender = bufferContextDiplomat_.Access<BufferContext::ToolLender>();
	BufferContext::ToolLender::LicenceType<BufferContext::BufferCreator> licence{};
	auto& bufferCreator = bufferToolLender.Lend<BufferContext::BufferCreator>(licence);

	//UploadStructuredBufferでバッファを作成する
	UploadStructuredBufferDescription desc
	(
		(UINT)sizeof(LightTypeTraits<type>::LightClass),
		LightTypeTraits<type>::kNumCreate,
		0
	);

	return bufferCreator.CreateWithBuffer(desc, LightTypeTraits<type>::kName + "Arr");
}


template
LightContext::LightCreator::BufferCreator::LightArrBuf LightContext::LightCreator::BufferCreator::CreateLightArrBuffer < StructuredBufferLightData::Type::kPointLight>
(
	BufferContextDiplomat& bufferContextDiplomat_
);

template
LightContext::LightCreator::BufferCreator::LightArrBuf LightContext::LightCreator::BufferCreator::CreateLightArrBuffer < StructuredBufferLightData::Type::kDirectionalLight>
(
	BufferContextDiplomat& bufferContextDiplomat_
);
