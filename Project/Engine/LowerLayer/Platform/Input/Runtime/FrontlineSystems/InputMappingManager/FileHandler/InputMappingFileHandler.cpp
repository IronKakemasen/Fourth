#include "PreCompileHeader.h"
#include "InputMappingFileHandler.h"
#include "../../MappedInput/MappedInput.h"

using namespace InputTag;


void InputContext::FrontlineSystems::InputMappingManager::FileHandler::Load
(
	std::string const& sceneName_,
	MappedInput& mappedInput_
)
{
	std::string jsonFileName = sceneName_ + "/" + kActionConfigJsonName;

	auto root = Miyajison::Get()->OpenRead(jsonFileName);

	if (!root.IsValid()) return;

	//Action一覧を取得
	auto actionNames = root.Load<std::vector<std::string>>(kKeyActionNames);

	for (auto const& actionName : actionNames)
	{
		mappedInput_.CreateAction(actionName);
	}

	//Keyboard読み込み
	auto keyboardNode = root.Child(kKeyboard);

	if (keyboardNode.IsValid())
	{
		for (auto const& actionName : actionNames)
		{
			auto actionNode = keyboardNode.Child(actionName);

			if (!actionNode.IsValid()) continue;

			auto inputArrays =
				actionNode.Load<std::vector<std::vector<std::string>>>(kKeyInputs);

			auto detectionArrays =
				actionNode.Load<std::vector<std::vector<std::string>>>(kKeyDetections);

			if (inputArrays.size() != detectionArrays.size()) continue;

			for (size_t i = 0; i < inputArrays.size(); ++i)
			{
				if (inputArrays[i].size() != detectionArrays[i].size()) continue;

				MappedAction<InputTag::KeyType>::Inputs inputs;

				for (size_t j = 0; j < inputArrays[i].size(); ++j)
				{
					auto key = ToKeyType(inputArrays[i][j]);
					auto detection = ToInputDetection(detectionArrays[i][j]);

					if (key == InputTag::KeyType::kNone ||
						detection == InputTag::InputDetection::kCount)
					{
						inputs.clear();
						break;
					}

					inputs.emplace_back(key, detection);
				}

				if (!inputs.empty())
				{
					mappedInput_.MapInput<InputTag::KeyType>(
						std::move(inputs), actionName);
				}
			}
		}
	}

	//Pad読み込み
	auto gamePadNode = root.Child(kKeyPad);

	if (gamePadNode.IsValid())
	{
		for (auto const& actionName : actionNames)
		{
			auto actionNode = gamePadNode.Child(actionName);

			if (!actionNode.IsValid()) continue;

			auto inputArrays = actionNode.Load<std::vector<std::vector<std::string>>>(kKeyInputs);
			auto detectionArrays = actionNode.Load<std::vector<std::vector<std::string>>>(kKeyDetections);

			if (inputArrays.size() != detectionArrays.size()) continue;

			for (size_t i = 0; i < inputArrays.size(); ++i)
			{
				if (inputArrays[i].size() != detectionArrays[i].size()) continue;

				MappedAction<InputTag::PadButton>::Inputs inputs;

				for (size_t j = 0; j < inputArrays[i].size(); ++j)
				{
					auto button = ToPadButton(inputArrays[i][j]);
					auto detection = ToInputDetection(detectionArrays[i][j]);

					if (button == InputTag::PadButton::kNone || detection == InputTag::InputDetection::kCount)
					{
						inputs.clear();
						break;
					}

					inputs.emplace_back(button, detection);
				}

				if (!inputs.empty())
				{
					mappedInput_.MapInput<InputTag::PadButton>(std::move(inputs), actionName);
				}
			}
		}
	}

}

void InputContext::FrontlineSystems::InputMappingManager::FileHandler::Save
(
	std::string const& sceneName_,
	MappedInput& mappedInput_
)
{
	std::string jsonFileName = sceneName_ + "/" + kActionConfigJsonName;

}
