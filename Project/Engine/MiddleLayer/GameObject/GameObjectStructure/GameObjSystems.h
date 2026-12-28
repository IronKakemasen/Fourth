#pragma once
#include "../../../Math/Transform/Transform.h"
#include "../../../LowerLayer/Resource/Model/Runtime/ModelManipulator/ModelManipulator.h"
#include "../../../LowerLayer/Resource/Light/Runtime/LightManipulator/LightManipulator.h"

using GameObjSystems = 
std::tuple
<
	std::unique_ptr<Transform>,
	std::unique_ptr<ModelManipulator>,
	std::unique_ptr<LightManipulator>

>;