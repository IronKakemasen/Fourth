#pragma once
struct Vector3;

template<typename T>
struct Vector4;

class SceneDebugInterface
{
	struct ImGuiWrapper
	{
	public:
		void Text(const char* text_);
		void Separator();
		void SameLine();

		bool Button(const char* label_);
		void Checkbox(const char* label_, bool& value_);

		template<typename ValueType>
		void Slider(const char* label_, ValueType& value_, ValueType min_, ValueType max_);
		void DragVector3(const char* label_, Vector3& vec3_, float speed_ = 0.01f);
		void ColorEdit4(const char* label_, Vector4<float>& vec4_);
	};

public:

	SceneDebugInterface() = default;

	auto& RefImGuiWrapper()
	{
		return imGuiWrapper;
	}

private:

	ImGuiWrapper imGuiWrapper;
};


template<>
void SceneDebugInterface::ImGuiWrapper::Slider(const char* label_, int& value_, int min_, int max_);

template<>
void SceneDebugInterface::ImGuiWrapper::Slider(const char* label_, float& value_, float min_, float max_);
