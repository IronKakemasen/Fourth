#pragma once
#include "../InputMappingManager.h"

class InputContext::FrontlineSystems::InputMappingManager::FileHandler
{
	friend class InputMappingManager;

	static void Load(std::string const& sceneName_, MappedInput& mappedInput_);
	static void WriteIn(std::string const& sceneName_, MappedInput const& mappedInput_);
	static void Save(std::string const& sceneName_);
	static bool IsDirty(std::string const& sceneName_);

private:

	//アクションでマッピング入力の設定が詰まったジェーソンファイル名
	static inline std::string const kActionConfigJsonName = "MappedInput";
	//ジェーソンファイルに記録するキー名
	static inline std::string const kKeyActionNames = "ActionNames";
	static inline std::string const kKeyInputs = "Inputs";
	static inline std::string const kKeyDetections = "Detections";
	static inline std::string const kKeyboard = "Keyboard";
	static inline std::string const kKeyPad = "GamePad";

};

