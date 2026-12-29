#include "PreCompileHeader.h"
#include "RenderingTestScene.h"

#include "../../../GameObject/GameObjectPreset/GridFloor/GridFloor.h"
#include "../../../GameObject/GameObjectPreset/LightTester/LightTester.h"
#include "../../../GameObject/GameObjectPreset/ManyCubes/ManyCubes.h"


#include "../../../../LowerLayer/Resource/Camera/PresetCameras/PresetCameraIncludes.h"



void RenderingTestScene::Init()
{
	CreateObj<GridFloor>("GridFloor");
	CreateObj<LightTester>("LightTester");
	CreateObj<ManyCubes>("ManyCubes");

}



