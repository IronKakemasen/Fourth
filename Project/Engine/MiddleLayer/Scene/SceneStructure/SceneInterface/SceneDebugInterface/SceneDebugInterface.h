#pragma once
struct Vector3;

template<typename T>
struct Vector4;

class SceneDebugInterface
{
public:

	//触りやすいようにタグを定義
	enum class SystemTag
	{
		kImgui
	};

	SceneDebugInterface();

	template<SystemTag tag>
	auto& RefSystem()
	{
		return *std::get<std::unique_ptr<typename TagTraits<tag>::ClassType>>(systems);
	}

private:

	class ImGuiWrapper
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

	std::tuple
	<
		std::unique_ptr<ImGuiWrapper>
	> systems;

	template<SystemTag tag>
	struct TagTraits;
};


template<>
struct SceneDebugInterface::TagTraits<SceneDebugInterface::SystemTag::kImgui>
{
	using ClassType = ImGuiWrapper;
};

template<>
void SceneDebugInterface::ImGuiWrapper::Slider(const char* label_, int& value_, int min_, int max_);

template<>
void SceneDebugInterface::ImGuiWrapper::Slider(const char* label_, float& value_, float min_, float max_);
