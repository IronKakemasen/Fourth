#include "PreCompileHeader.h"
#include "DefaultDebugCamera.h"
#include "CameraSpecification.h"


void DefaultDebugCamera::Update(SceneRuntimeInterface& runtimeInterface_)
{

}

void DefaultDebugCamera::Debug(SceneDebugInterface& debugInterface_)
{
	auto& imguiInterface = debugInterface_.RefSystem<SceneDebugInterface::SystemTag::kImgui>();
}

void DefaultDebugCamera::Reset(SceneRuntimeInterface& sceneRuntimeInterface_)
{

}
