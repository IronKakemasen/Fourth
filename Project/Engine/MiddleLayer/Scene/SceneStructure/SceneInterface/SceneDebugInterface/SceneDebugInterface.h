#pragma once
#include "../../../SceneContext.h"

struct Vector3;

template<typename T>
struct Vector4;

class SceneDebugInterface
{
public:

	//触りやすいようにタグを定義
	enum class SystemTag
	{
		kImgui,
		kFileIO
	};

	SceneDebugInterface(SceneContext::FrontlineSystems& sceneSystems_);

	template<SystemTag tag>
	auto& RefSystem()
	{
		return *std::get<std::unique_ptr<typename TagTraits<tag>::ClassType>>(systems);
	}

private:

	class FileIO
	{
	public:

		FileIO(SceneContext::FrontlineSystems& sceneSystems_);

		//読み込む対象のジェーソンファイルのサブフォルダとファイル名を引数へ
		//戻り値をOpenReadNode()とかに入れてください
		std::string GetJsonFileName(std::vector<std::string> const& subFolders_, std::string const& fileName_)const;
		//対象のジェーソンファイルからnest_分掘ったノードを返します。
		ReadNode OpenReadNode(std::string const& jsonFileName_, std::vector<std::string> const& nest_ = {})const;
		WriteNode OpenWriteNode(std::string const& jsonFileName_, std::vector<std::string> const& nest_ = {})const;
		void SaveButton(std::string const& jsonFileName_)const;

	private:

		SceneContext::FrontlineSystems& sceneSystems;
	};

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
		std::unique_ptr<ImGuiWrapper>,
		std::unique_ptr<FileIO>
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
struct SceneDebugInterface::TagTraits<SceneDebugInterface::SystemTag::kFileIO>
{
	using ClassType = FileIO;
};

template<>
void SceneDebugInterface::ImGuiWrapper::Slider(const char* label_, int& value_, int min_, int max_);

template<>
void SceneDebugInterface::ImGuiWrapper::Slider(const char* label_, float& value_, float min_, float max_);
