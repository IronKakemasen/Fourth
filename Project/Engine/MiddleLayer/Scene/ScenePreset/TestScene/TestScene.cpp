#include "PreCompileHeader.h"
#include "TestScene.h"


#include "../../../GameObject/GameObjectPreset/GridFloor/GridFloor.h"
#include "../../../../LowerLayer/Resource/Camera/PresetCameras/PresetCameraIncludes.h"



void TestScene::Init()
{
	CreateObj<GridFloor>("GridFloor");

	CreateCamera<SocketTag::kNone,DefaultDebugCamera>("TestCam");

}


