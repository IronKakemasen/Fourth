#include "PreCompileHeader.h"
#include "Materials.h"


//外部
#include "ImGuiInterface.h"


Materials::Materials(UINT materialID_)
	:materialID(materialID_)
{
	//全パラメーターのマテリアルのダーティカウントをダブルバッファ分にしておく(オン)にする
	for (UINT i = 0;i < Material::kNumParamExists;++i)
	{
		dirtyArr[i] = (UINT)ProjectConfig::Render::NumBuffer::kDoubleBuffer;
	}
}

template<>
void Materials::DebugParams<Material::Type::kStandard>()
{
	static constexpr float kMinRoughness = 0.045f;

	auto* standardGPU = GetPtr<Material::Type::kStandard>();
	if (!standardGPU) return;
	
	ImGuiInterface::BulletText("[StandardGPU]");
	ImGuiInterface::ColorEdit4("BaseColor", standardGPU->baseColor);
	ImGuiInterface::Slider("Roughness", standardGPU->roughness, kMinRoughness, 1.0f);
	ImGuiInterface::Slider("Metalic", standardGPU->metallic, 0.0f, 1.0f);
}

template<>
void Materials::DebugParams<Material::Type::kGridLine>()
{
	auto* gridLine = GetPtr<Material::Type::kGridLine>();
	if (!gridLine) return;
	
	ImGuiInterface::BulletText("[GridLine]");
	ImGuiInterface::ColorEdit4("GridColor", gridLine->gridColor);
	ImGuiInterface::ColorEdit4("BackGroundColor", gridLine->backgroundColor);
}

void Materials::Debug()
{
	DebugParams<Material::Type::kStandard>();
	DebugParams<Material::Type::kGridLine>();
}
