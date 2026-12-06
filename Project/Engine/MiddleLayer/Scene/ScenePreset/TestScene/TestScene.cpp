#include "PreCompileHeader.h"
#include "TestScene.h"


#include "../../../GameObject/GameObjectPreset/GridFloor/GridFloor.h"
#include "../../../../LowerLayer/Resource/Camera/PresetCameras/PresetCameraIncludes.h"



void TestScene::Init()
{
	CreateObj<GridFloor>("GridFloor");

	CameraDesc desc;
	desc.pos = { 0.0f,10.0f,-5.0f };
	CreateCamera<SocketTag::kNone,DefaultDebugCamera>(desc,"TestCam");

}


