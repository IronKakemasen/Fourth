#include "SceneDebugInterface.h"
#include "ImGuiInterface.h"


SceneDebugInterface::SceneDebugInterface()
{
	std::get<std::unique_ptr<SceneDebugInterface::ImGuiWrapper>>(systems) =
		std::make_unique<SceneDebugInterface::ImGuiWrapper>();
	Logger::Log("Instantiate: DebugInterface::ImGuiWrapper", "SceneDebugInterface.cpp");


}


void SceneDebugInterface::ImGuiWrapper::Text(const char* text_)
{
	ImGuiInterface::Text(text_);
}

void SceneDebugInterface::ImGuiWrapper::Separator()
{
	ImGuiInterface::Separator();
}

void SceneDebugInterface::ImGuiWrapper::SameLine()
{
	ImGuiInterface::SameLine();
}

template<>
void SceneDebugInterface::ImGuiWrapper::Slider(const char* label_, int& value_, int min_, int max_)
{
	ImGuiInterface::Slider(label_, value_, min_, max_);
}

template<>
void SceneDebugInterface::ImGuiWrapper::Slider(const char* label_, float& value_, float min_, float max_)
{
	ImGuiInterface::Slider(label_, value_, min_, max_);
}


bool SceneDebugInterface::ImGuiWrapper::Button(const char* label_)
{
	return ImGuiInterface::Button(label_);
}

void SceneDebugInterface::ImGuiWrapper::Checkbox(const char* label_, bool& value_)
{
	ImGuiInterface::Checkbox(label_, value_);
}

void SceneDebugInterface::ImGuiWrapper::DragVector3
(
	const char* label_, Vector3& vec3_, float speed_
)
{
	ImGuiInterface::DragVector3(label_, vec3_, speed_);
}

void SceneDebugInterface::ImGuiWrapper::ColorEdit4
(
	const char* label_, Vector4<float>& vec4_
)
{
	ImGuiInterface::ColorEdit4(label_, vec4_);
}

