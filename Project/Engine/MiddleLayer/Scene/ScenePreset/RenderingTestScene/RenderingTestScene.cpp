#include "PreCompileHeader.h"
#include "RenderingTestScene.h"

#include "../../../GameObject/GameObjectPreset/GridFloor/GridFloor.h"
#include "../../../../LowerLayer/Resource/Camera/PresetCameras/PresetCameraIncludes.h"



using namespace StructuredBufferCameraData;

void RenderingTestScene::Init()
{
	CreateObj<GridFloor>("GridFloor");

	CameraDesc desc;
	desc.pos = { 0,5,-3 };
	desc.lookDir = { 0.0f,-0.75f,1.0f };


	CreateCamera<SocketTag::kMain,DefaultDebugCamera>(desc, "testCam");

}



