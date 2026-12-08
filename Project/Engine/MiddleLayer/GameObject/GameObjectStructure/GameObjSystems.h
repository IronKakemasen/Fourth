#pragma once
#include "../../../Math/Transform/Transform.h"
#include "../../../LowerLayer/Resource/Model/Runtime/ModelManuplater/ModelManuplater.h"


using GameObjSystems = 
std::tuple
<
	std::unique_ptr<Transform>,
	std::unique_ptr<ModelManuplater>

>;