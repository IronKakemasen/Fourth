#include "PreCompileHeader.h"
#include "LightDataBatcher.h"
#include "../../LightStructure/AllLightsInclude.h"


//外部
#include "../../../../Buffer/BufferContextDiplomats.h"
#include "../../../../Buffer/Runtime/BufferDispatcher/BufferDispatcher.h"
#include "../../../../Buffer/BufferDefinition/AllBuffersInclude.h"

#include "../../../../../Math/Quaternion/Quaternion.h"

using namespace Light;

LightContext::LightDataBatcher::LightDataBatcher(NexusFieldProof proof_)
{

}

void LightContext::LightDataBatcher::SetBufferIDArr
(
	NexusFieldProof proof_,
	std::array<BufferUniqueID, (UINT)Type::kCount> const& idArr_
)
{
	for (UINT i{};i < (UINT)Type::kCount;++i)
	{
		batchInfoArr[i].dstWriteInBufID = idArr_[i];
	}
}

void LightContext::LightDataBatcher::Batch
(
	AgentKey key_,
	FrontlineSystems::LightContainer::ContainersConstRef const& containers_,
	UINT const frameIndex_,
	BufferContextDiplomat& bufferContextDiplomat_
)
{
	BatchLightData<Type::kDirectionalLight>
	(
		containers_,
		frameIndex_,
		bufferContextDiplomat_
	);

	BatchLightData<Type::kPointLight>
	(
		containers_,
		frameIndex_,
		bufferContextDiplomat_
	);

	BatchLightData<Type::kSpotLight>
	(
		containers_,
		frameIndex_,
		bufferContextDiplomat_
	);

	BatchLightData<Type::kRectLight>
	(
		containers_,
		frameIndex_,
		bufferContextDiplomat_
	);

}

template<>
void LightContext::LightDataBatcher::BatchLightData<Type::kDirectionalLight>
(
	FrontlineSystems::LightContainer::ContainersConstRef const& containers_,
	UINT const frameIndex_,
	BufferContextDiplomat& bufferContextDiplomat_
)
{
	//範囲バッチングするための受け皿
	static std::vector<LightTypeTraits<Type::kDirectionalLight>::LightClassGPU> 
		batchCache(LightTypeTraits<Type::kDirectionalLight>::kNumCreate);

	//ソースデータ
	auto const& lights = WatchLights<Type::kDirectionalLight>(containers_);
	//バッチする数
	auto& numNeedBatch = StartBatching<Type::kDirectionalLight>();

	for (auto const& light : lights)
	{
		auto const& src = light->lightParam;

		if (!src.isActive) continue;

		auto& dst = batchCache[numNeedBatch];
		dst.dir = (src.dir.LengthSq() > 0.0f) ? src.dir.GetNormalized() : Vector3{1.0f, 0.0f, 0.0f};
		dst.color = src.color;
		dst.intensity = src.intensity;

		//バッチする回数プラス
		numNeedBatch++;

#ifdef _DEBUG

		//随所で個数制限はしているけども念のため
		if (numNeedBatch >= batchCache.size()) break;

#endif // _DEBUG

	}

	//アクティブなライトの数が0ならリターン
	if (numNeedBatch == 0) return;

	//バッファIDから実体を取得
	auto* uploadStBuf = batchInfoArr[(UINT)Type::kDirectionalLight].GetBuf(bufferContextDiplomat_);

	//書き込む
	uploadStBuf->WriteRange(frameIndex_, batchCache, size_t(numNeedBatch));
}

template<>
void LightContext::LightDataBatcher::BatchLightData<Type::kPointLight>
(
	FrontlineSystems::LightContainer::ContainersConstRef const& containers_,
	UINT const frameIndex_,
	BufferContextDiplomat& bufferContextDiplomat_
)
{
	//範囲バッチングするための受け皿
	static std::vector<LightTypeTraits<Type::kPointLight>::LightClassGPU>
		batchCache(LightTypeTraits<Type::kPointLight>::kNumCreate);

	//ソースデータ
	auto const& lights = WatchLights<Type::kPointLight>(containers_);
	//バッチする数
	auto& numNeedBatch = StartBatching<Type::kPointLight>();

	for (auto const& light : lights)
	{
		auto const& src = light->lightParam;

		if (!src.isActive) continue;

		auto& dst = batchCache[numNeedBatch];
		dst.invSqrRadius = (src.radius > 0.0f) ? 1.0f / (src.radius * src.radius) : 0.0f;
		dst.color = src.color;
		dst.intensity = src.intensity;
		dst.worldPos = src.worldPos;

		//バッチする回数プラス
		numNeedBatch++;

#ifdef _DEBUG

		//随所で個数制限はしているけども念のため
		if (numNeedBatch >= batchCache.size()) break;

#endif // _DEBUG
	}

	//アクティブなライトの数が0ならリターン
	if (numNeedBatch == 0) return;

	//バッファIDから実体を取得
	auto* uploadStBuf = batchInfoArr[(UINT)Type::kPointLight].GetBuf(bufferContextDiplomat_);

	//書き込む
	uploadStBuf->WriteRange(frameIndex_, batchCache, size_t(numNeedBatch));
}

template<>
void LightContext::LightDataBatcher::BatchLightData<Type::kSpotLight>
(
	FrontlineSystems::LightContainer::ContainersConstRef const& containers_,
	UINT const frameIndex_,
	BufferContextDiplomat& bufferContextDiplomat_
)
{
	//範囲バッチングするための受け皿
	static std::vector<LightTypeTraits<Type::kSpotLight>::LightClassGPU>
		batchCache(LightTypeTraits<Type::kSpotLight>::kNumCreate);
	
	//角度の制限と変換用
	constexpr float kDegToRad = MathConstants::kPi / 180.0f;
	constexpr float kMinOuterAngleDeg = 0.1f;
	constexpr float kMaxOuterAngleDeg = 89.0f;
	constexpr float kMinCosRange = 1.0e-4f;
	
	//ソースデータ
	auto const& lights = WatchLights<Type::kSpotLight>(containers_);
	
	//バッチする数
	auto& numNeedBatch = StartBatching<Type::kSpotLight>();
	
	for (auto const& light : lights)
	{
		auto const& src = light->lightParam;
		if (!src.isActive) continue;
		
		auto& dst = batchCache[numNeedBatch];
		
		//内角<=外角、外角は(0,90)度の範囲に収める
		float const outerDeg = std::clamp(src.outerAngleDeg, kMinOuterAngleDeg, kMaxOuterAngleDeg);
		float const innerDeg = std::clamp(src.innerAngleDeg, 0.0f, outerDeg);
		float const cosOuter = std::cos(outerDeg * kDegToRad);
		float const cosInner = std::cos(innerDeg * kDegToRad);
		
		//角度減衰: saturate(dot * scale + offset)
		float const angleScale = 1.0f / Comparison::Max(cosInner - cosOuter, kMinCosRange);
		dst.worldPos = src.worldPos;
		dst.intensity = src.intensity;
		dst.color = src.color;
		dst.invSqrRadius = (src.radius > 0.0f) ? 1.0f / (src.radius * src.radius) : 0.0f;
		dst.dir = (src.dir.LengthSq() > 0.0f) ? src.dir.GetNormalized() : Vector3{ 0.0f, -1.0f, 0.0f };
		dst.angleScale = angleScale;
		dst.angleOffset = -cosOuter * angleScale;
		
		//バッチする回数プラス
		
		numNeedBatch++;

#ifdef _DEBUG
		
		//随所で個数制限はしているけども念のため
		if (numNeedBatch >= batchCache.size()) break;

#endif // _DEBUG

	}

	//アクティブなライトの数が0ならリターン
	if (numNeedBatch == 0) return;
	
	//バッファIDから実体を取得
	auto* uploadStBuf = batchInfoArr[(UINT)Type::kSpotLight].GetBuf(bufferContextDiplomat_);
	
	//書き込む
	uploadStBuf->WriteRange(frameIndex_, batchCache, size_t(numNeedBatch));
}

template<>
void LightContext::LightDataBatcher::BatchLightData<Type::kRectLight>
(
	FrontlineSystems::LightContainer::ContainersConstRef const& containers_,
	UINT const frameIndex_,
	BufferContextDiplomat& bufferContextDiplomat_
)
{
	//範囲バッチングするための受け皿
	static std::vector<LightTypeTraits<Type::kRectLight>::LightClassGPU>
		batchCache(LightTypeTraits<Type::kRectLight>::kNumCreate);
	
	//ソースデータ
	auto const& lights = WatchLights<Type::kRectLight>(containers_);
	
	//バッチする数
	auto& numNeedBatch = StartBatching<Type::kRectLight>();
	
	for (auto const& light : lights)
	{
		auto const& src = light->lightParam;
		if (!src.isActive) continue;
		
		auto& dst = batchCache[numNeedBatch];
		
		//回転(x:ピッチ y:ヨー z:ロール)から面の2軸を作る。単位クォータニオンなので直交・正規化済み
		Quaternion rotation;
		
		DirectX::XMStoreFloat4
		(
			&rotation.data,
			DirectX::XMQuaternionRotationRollPitchYaw
			(
				src.rotationDeg.data.x * MathConstants::kInv_Radian,
				src.rotationDeg.data.y * MathConstants::kInv_Radian,
				src.rotationDeg.data.z * MathConstants::kInv_Radian
			)
		);

		dst.worldPos = src.worldPos;
		dst.intensity = src.intensity;
		dst.color = src.color;
		dst.invSqrRadius = (src.radius > 0.0f) ? 1.0f / (src.radius * src.radius) : 0.0f;
		dst.axisX = rotation.RotateVector(Vector3{ 1.0f, 0.0f, 0.0f });
		dst.axisY = rotation.RotateVector(Vector3{ 0.0f, 1.0f, 0.0f });
		dst.halfWidth = Comparison::Max(src.width, 0.0f) * 0.5f;
		dst.halfHeight = Comparison::Max(src.height, 0.0f) * 0.5f;
		
		//バッチする回数プラス
		numNeedBatch++;

#ifdef _DEBUG

		//随所で個数制限はしているけども念のため
		if (numNeedBatch >= batchCache.size()) break;

#endif // _DEBUG

	}

	//アクティブなライトの数が0ならリターン
	if (numNeedBatch == 0) return;
	
	//バッファIDから実体を取得
	auto* uploadStBuf = batchInfoArr[(UINT)Type::kRectLight].GetBuf(bufferContextDiplomat_);
	
	//書き込む
	uploadStBuf->WriteRange(frameIndex_, batchCache, size_t(numNeedBatch));
}

std::array<UINT, (UINT)Light::Type::kCount> LightContext::LightDataBatcher::WatchNumLightsAreActivate(AgentKey key_)const
{
	std::array<UINT, (UINT)Light::Type::kCount> numLightsAreActivate;
	for (UINT i{};i < (UINT)Light::Type::kCount;++i)
	{
		numLightsAreActivate[i] = batchInfoArr[i].numBatched;
	}

	return numLightsAreActivate;
}

UploadStructuredBuffer* LightContext::LightDataBatcher::BatchInfo::GetBuf(BufferContextDiplomat& bufferContextDiplomat_)
{
	//バッファディスパッチャーを借りてバッファIDから実体を検索
	auto& toolLender = bufferContextDiplomat_.Access<BufferContext::ToolLender>();
	auto& bufDispatcher = toolLender.Lend<BufferContext::BufferDispatcher>
		(BufferContext::ToolLender::LicenceType<BufferContext::BufferDispatcher>{});

	auto* dstWriteInBuf = bufDispatcher.Dispatch(dstWriteInBufID);

	return static_cast<UploadStructuredBuffer*>(dstWriteInBuf);
}
