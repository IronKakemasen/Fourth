#pragma once
#include "../SceneBehavior.h"

//外部
#include "../../../../LowerLayer/Resource/Model/Runtime/FrontlineSystems/ModelFrontlineSystems.h"

#include "../../../../../Assets/Shared/StructuredBufferCameraData.h"

#include "../../../../LowerLayer/Resource/Light/Runtime/FrontlineSystems/LightFrontlineSystems.h"

class CameraBehavior;
struct MaterialBatchFormat;

struct SceneBehavior::Output
{
	friend class SceneBehavior;

	auto const& WatchUsingCamera()const { return *usingCamera; }
	auto const* WatchModelContainer()const { return modelContainer; }
	auto const* WatchLightContainer()const { return lightContainer; }
	bool DoBatchStatics()const 
	{
		return (leftStaticBatchingCnt <= (UINT)ProjectConfig::Render::NumBuffer::kDoubleBuffer) ||
			alwaysUpdateStatic; 
	}

	auto const& WatchCollectedMaterialBatchFormatsArr()const{return (*materialBatchFormatsPtr);}

private:
	
	//全描画対象のバッチングに必要なMaterialBatchFormatのコンテナ
	std::array<std::vector<MaterialBatchFormat>, (UINT)Materials::UpdateType::kCount>*
		materialBatchFormatsPtr = nullptr;
	
	//使用しているカメラ。更新必要
	std::unordered_map<StructuredBufferCameraData::SocketTag, CameraBehavior*>* usingCamera;
	
	//このシーンのモデルコンテナ
	ModelContext::FrontlineSystems::ModelContainer const* modelContainer = nullptr;
	
	//このシーンのライトのコンテナ
	LightContext::FrontlineSystems::LightContainer const* lightContainer = nullptr;

	//static対象を毎回バッチング処理しないようにするため
	UINT leftStaticBatchingCnt = (UINT)ProjectConfig::Render::NumBuffer::kDoubleBuffer;
	//staticなものを常にバッチング処理するかどうか。sceneBehaviorのもつalwaysUpdateStaticと同じ
	bool alwaysUpdateStatic = false;
};

