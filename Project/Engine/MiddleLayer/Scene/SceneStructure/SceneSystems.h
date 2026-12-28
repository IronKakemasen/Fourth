#pragma once
#include "../SceneContext.h"

//外部
#include "../../GameObject/GameObjectContext.h"

#include "../../../LowerLayer/Resource/Camera/CameraContext.h"

#include "../../../LowerLayer/Resource/Model/ModelContext.h"

#include "../../../LowerLayer/Resource/Material/MaterialContext.h"

#include "../../../LowerLayer/Resource/Light/LightContext.h"

#include "../../../LowerLayer/Platform/Input/InputContext.h"

#include "../../../LowerLayer/Platform/Frame/FrameContext.h"

#include "../../../LowerLayer/Platform/Audio/AudioContext.h"



//シーンで使用する、他コンテキスの機能で構成されるシステム群
using SceneSystems = std::tuple
<
	CameraContext::FrontlineSystems*,
	ModelContext::FrontlineSystems*,
	GameObjectContext::FrontlineSystems*,
	MaterialContext::FrontlineSystems*,
	SceneContext::FrontlineSystems*,
	InputContext::FrontlineSystems*,
	FrameContext::FrontlineSystems*,
	AudioContext::FrontlineSystems*,
	LightContext::FrontlineSystems*
>;
