#pragma once
#include "../../../Math/Transform/Transform.h"
#include "../../../LowerLayer/Resource/Model/Runtime/ModelManiplater/ModelManiplater.h"


using GameObjSystems = 
std::tuple
<
	std::unique_ptr<Transform>,
	std::unique_ptr<ModelManiplater>

>;