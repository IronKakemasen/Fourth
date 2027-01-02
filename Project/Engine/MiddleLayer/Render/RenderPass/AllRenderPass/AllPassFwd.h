#pragma once

class SceneOpaque;
class SceneCompositor;
class SceneTransparent;

using AllPassPtr = std::tuple
<
	SceneOpaque*, SceneCompositor*, SceneTransparent*
>;

using AllPassClasses = std::tuple
<
	SceneOpaque, SceneCompositor, SceneTransparent
>;