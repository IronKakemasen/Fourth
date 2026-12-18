#pragma once
#include "../SceneContext.h"

//外部
#include "../../GameObject/GameObjectContext.h"

#include "../../../LowerLayer/Resource/Camera/CameraContext.h"

#include "../../../LowerLayer/Resource/Model/ModelContext.h"

#include "../../../LowerLayer/Resource/Material/MaterialContext.h"

#include "../../../LowerLayer/Platform/InputContext/InputContext.h"

#include "../../../LowerLayer/Platform/FrameContext/FrameContext.h"

#include "../../../LowerLayer/Platform/AudioContext/AudioContext.h"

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
	AudioContext::FrontlineSystems*
>;
