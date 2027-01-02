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

void Materials::Debug()
{
	DebugParams<Material::Type::kStandard>();
	DebugParams<Material::Type::kGridLine>();
	DebugParams<Material::Type::kTransparent>();
}


template<>
void Materials::DebugParams<Material::Type::kStandard>()
{
	auto* standardGPU = GetPtr<Material::Type::kStandard>();
	if (!standardGPU) return;
	
	ImGuiInterface::BulletText("[StandardGPU]");
	ImGuiInterface::ColorEdit4("BaseColor", standardGPU->baseColor);
	ImGuiInterface::Slider("Roughness", standardGPU->roughness, 0.045f, 1.0f);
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

template<>
void Materials::DebugParams<Material::Type::kTransparent>()
{
	auto* transparent = GetPtr<Material::Type::kTransparent>();
	if (!transparent) return;

	ImGuiInterface::BulletText("[StandardGPU]");
	ImGuiInterface::ColorEdit4("BaseColor", transparent->baseColor);
	ImGuiInterface::Slider("Roughness", transparent->roughness, 0.045f, 1.0f);
	ImGuiInterface::Slider("Metalic", transparent->metallic, 0.0f, 1.0f);
}

