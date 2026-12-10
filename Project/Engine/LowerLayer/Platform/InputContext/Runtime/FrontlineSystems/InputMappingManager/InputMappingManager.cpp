#include "PreCompileHeader.h"
#include "InputMappingManager.h"
#include "../MappedInput/MappedInput.h"


//外部
#include "../../../../../DebugSystem/Runtime/ImGuiDebugger/WorkspaceWindow/WorkspaceWindow.h"


using namespace InputTag;

InputContext::FrontlineSystems::InputMappingManager::InputMappingManager(NexusFieldProof proof_)
{

}

void InputContext::FrontlineSystems::InputMappingManager::Update(MappedInput& mappedInput_)
{
#ifndef NDEBUG

	ImGuiInterface::Window workspaceWindow
	(
		DebugContext::ImGuiDebugger::WorkspaceWindow::kWindowName,
		DebugContext::ImGuiDebugger::WorkspaceWindow::kWindowAttach
	);

	if (ImGuiInterface::BeginTabBarBool(DebugContext::ImGuiDebugger::WorkspaceWindow::kTabBarName))
	{
		if (ImGuiInterface::BeginTabItemBool("Input"))
		{
			ValidateSelectedAction(mappedInput_);

			if (ImGuiInterface::BeginTabBarBool("InputToolTabBar"))
			{
				//アクションを作成する
				if (ImGuiInterface::BeginTabItemBool("CreateAction"))
				{
					CreateAction(mappedInput_);
					ImGuiInterface::EndTabItem();
				}

				//選択したアクションをマッピングする
				if (ImGuiInterface::BeginTabItemBool("MapAction"))
				{
					MapAction(mappedInput_);
					ImGuiInterface::EndTabItem();
				}

				//アクション一覧
				if (ImGuiInterface::BeginTabItemBool("Actions"))
				{
					ShowMappedActions(mappedInput_);
					ImGuiInterface::EndTabItem();
				}

				ImGuiInterface::EndTabBar();
			}

			ImGuiInterface::EndTabItem();
		}

		ImGuiInterface::EndTabBar();
	}

#endif
}

void InputContext::FrontlineSystems::InputMappingManager::ValidateSelectedAction(MappedInput& mappedInput_)
{
	if (selectedAction.empty()) return;

	auto const& actions = mappedInput_.WatchAllCreatedActions();

	//選択中のアクションが存在しなければ選択を解除する
	if (std::find(actions.begin(), actions.end(), selectedAction) == actions.end())
	{
		selectedAction.clear();
	}
}

void InputContext::FrontlineSystems::InputMappingManager::CreateAction(MappedInput& mappedInput_)
{
	//アクションの追加
	ImGuiInterface::InputText("Action Name", newActionName);
	ImGuiInterface::SameLine();

	if (ImGuiInterface::Button("Add") && !newActionName.empty())
	{
		mappedInput_.CreateAction(newActionName);
		newActionName.clear();
	}

	ImGuiInterface::Separator();

	//アクション一覧を表示し削除選択をボタンを表示
	for (auto const& action : mappedInput_.WatchAllCreatedActions())
	{
		std::string actionNameCnv = "\"" + action + "\"";
		ImGuiInterface::TextColored
		(
			ImGuiInterface::Color<ImGuiInterface::kGreen>(),
			actionNameCnv.c_str()
		);

		ImGuiInterface::SameLine();

		//アクションの削除。そのアクションをマッピングしているものもすべて消す
		if (ImGuiInterface::Button(("Delete##" + action).c_str()))
		{
			//DeleteActionは、一覧の要素そのものを消す。
			std::string const deleteName = action;
			mappedInput_.DeleteAction(deleteName);

			if (selectedAction == deleteName)
			{
				selectedAction.clear();
			}

			break;
		}

		ImGuiInterface::SameLine();

		if (ImGuiInterface::Button(("Select##" + action).c_str()))
		{
			selectedAction = action;
		}

		//選択中です
		if (action == selectedAction)
		{
			ImGuiInterface::SameLine();
			ImGuiInterface::TextColored(ImGuiInterface::Color<ImGuiInterface::kYellow>(), "<- selected");
		}
	}
}

void InputContext::FrontlineSystems::InputMappingManager::MapAction(MappedInput& mappedInput_)
{
	if (selectedAction.empty())
	{
		ImGuiInterface::TextDisabled("Select an action in CreateAction tab.");
		return;
	}

	ImGuiInterface::TextColoredFormatable
	(
		ImGuiInterface::Color<ImGuiInterface::kGreen>(),
		"Selected Action: \"%s\"",
		selectedAction.c_str()
	);

	//入力デバイスの選択
	for (int i{};i < InputDeviceType::kCount;++i)
	{
		auto const nameCnv = "[" + InputDeviceName(InputDeviceType(i)) + "]";

		if (ImGuiInterface::RadioButtonBool(nameCnv.c_str(), i, (int)selectedDevice))
		{
			selectedDevice = InputDeviceType(i);
		}
	}

	//ボタンの検知方法
	for (UINT i{}; i < (UINT)InputDetection::kCount; ++i)
	{
		if (i != 0) ImGuiInterface::SameLine();

		if (ImGuiInterface::RadioButtonBool(DetectionName(InputDetection(i)).c_str(), (int)i, (int)selectedDetection))
		{
			selectedDetection = InputDetection(i);
		}
	}

	auto const detection = static_cast<InputDetection>(selectedDetection);

	ImGuiInterface::Separator();

	//キーボード
	if (selectedDevice == 0)
	{
		auto const& keyTypes = WatchAllKeyTypes();

		for (UINT i{}; i < keyTypes.size(); ++i)
		{
			auto const key = keyTypes[i];
			auto const& name = KeyNameTable(key);

			if (i % kNumColumns != 0) ImGuiInterface::SameLine();

			if (ImGuiInterface::Button((name + "##Key").c_str()))
			{
				mappedInput_.MapInput(key, detection, selectedAction);
			}
		}
	}
	else
	{
		//ゲームパッド
		ImGuiInterface::Text("GamePad Buttons");

		auto const& padButtons = WatchAllPadButtons();

		for (UINT i{}; i < padButtons.size(); ++i)
		{
			auto const button = padButtons[i];
			auto const& name = PadButtonNameTable(button);

			if (i % kNumColumns != 0) ImGuiInterface::SameLine();

			if (ImGuiInterface::Button((name + "##Pad").c_str()))
			{
				mappedInput_.MapInput(button, detection, selectedAction);
			}
		}
	}
}

void InputContext::FrontlineSystems::InputMappingManager::ShowMappedActions(MappedInput& mappedInput_)
{
	//作成したアクション一覧
	auto const& allActions = mappedInput_.WatchAllCreatedActions();

	if (allActions.empty())
	{
		ImGuiInterface::TextDisabled("no Actions have Cretaed yet");
		return;
	}

	//アクションに対してマップしたもの(キーボード)
	auto const& keyMap = mappedInput_.WatchActionToInputsMap<KeyType>();
	//そのゲームパッド
	auto const& padMap = mappedInput_.WatchActionToInputsMap<PadButton>();


	ImGuiInterface::BeginColumns("##actionsColum", 3);
	ImGuiInterface::NextColumn();
	ImGuiInterface::TextDisabled("[Keyboard]");
	ImGuiInterface::NextColumn();
	ImGuiInterface::TextDisabled("[GamePad]");
	ImGuiInterface::EndColumns();
	ImGuiInterface::Separator();
	ImGuiInterface::Separator();


	for (auto const& actionName : allActions)
	{
		ImGuiInterface::BeginColumns(("actionsColum##" + actionName).c_str(), 3);

		std::string actionNameCnv = "\"" + actionName + "\"";

		ImGuiInterface::TextColored
		(
			{ ImGuiInterface::Color<ImGuiInterface::kGreen>() },
			actionNameCnv.c_str()
		);

		ImGuiInterface::NextColumn();

		//キーボード
		//回しているアクションにでマッピングしているキーボードvecのイテレーター
		auto keyItr = keyMap.find(actionName);
		if (keyItr != keyMap.end())
		{
			for (auto const& input : keyItr->second)
			{
				auto const& name = KeyNameTable(input.first);

				ImGuiInterface::TextColoredFormatable
				(
					ImGuiInterface::Color<ImGuiInterface::kYellow>(),
					"%s / %s",
					name.c_str(),
					DetectionName(input.second).c_str()
				);

				ImGuiInterface::SameLine();

				//UnMapボタンの処理
				std::string const buttonID = "UnMap##Key" + name + std::to_string(static_cast<int>(input.second));

				if (ImGuiInterface::Button(buttonID.c_str()))
				{
					mappedInput_.UnMapInput(input.first, input.second, actionName);
					break;
				}
			}
		}


		ImGuiInterface::NextColumn();

		//ゲームパッド
		//キーボードのときと要領は同じ
		auto padItr = padMap.find(actionName);

		if (padItr != padMap.end())
		{
			for (auto const& input : padItr->second)
			{
				auto const& name = PadButtonNameTable(input.first);

				ImGuiInterface::TextColoredFormatable
				(
					ImGuiInterface::Color<ImGuiInterface::kYellow>(),
					"%s / %s",
					name.c_str(),
					DetectionName(input.second).c_str()
				);

				ImGuiInterface::SameLine();

				std::string const buttonID = "UnMap##Pad" + name + std::to_string(static_cast<int>(input.second));

				if (ImGuiInterface::Button(buttonID.c_str()))
				{
					mappedInput_.UnMapInput(input.first, input.second, selectedAction);
					break;
				}
			}
		}

		ImGuiInterface::EndColumns();

		ImGuiInterface::Separator();

	}
	

}

std::string const& InputContext::FrontlineSystems::InputMappingManager::InputDeviceName(InputDeviceType type_)const
{
	static std::string table[UINT(InputDeviceType::kCount)]
	{
		"KeyBoard",
		"GamePad"
	};

	return table[UINT(type_)];
}
