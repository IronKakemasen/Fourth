#include "PreCompileHeader.h"
#include "RenderingTestScene.h"

#include "../../../GameObject/GameObjectPreset/GridFloor/GridFloor.h"
#include "../../../../LowerLayer/Resource/Camera/PresetCameras/PresetCameraIncludes.h"



using namespace StructuredBufferCameraData;

void RenderingTestScene::Init()
{
	CreateObj<GridFloor>("GridFloor");
	CreateCamera<SocketTag::kMain,DefaultDebugCamera>(std::nullopt, "testCam");

}



