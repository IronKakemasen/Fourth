#include "PreCompileHeader.h"
#include "InputMappingManager.h"
#include "../../MappedInput/MappedInput.h"
#include "FileHandler/InputMappingFileHandler.h"



//外部
#include "../../../../../DebugSystem/Runtime/ImGuiDebugger/WorkspaceWindow/WorkspaceWindow.h"

using namespace InputTag;

InputContext::FrontlineSystems::InputMappingManager::InputMappingManager(NexusFieldProof proof_)
{

}

void InputContext::FrontlineSystems::InputMappingManager::Init
(
	std::string const& sceneName_,
	MappedInput& mappedInput_
)
{
	sceneName = sceneName_;

	//ジェーソンファイルからマッピング設定を読み込む
	FileHandler::Load(sceneName_, mappedInput_);
}


void InputContext::FrontlineSystems::InputMappingManager::Update(MappedInput& mappedInput_)
{

#ifndef NDEBUG

	//書き込む先のワークスペースウィンドウ
	ImGuiInterface::Window workspaceWindow
	(
		DebugContext::ImGuiDebugger::WorkspaceWindow::kWindowName,
		DebugContext::ImGuiDebugger::WorkspaceWindow::kWindowAttach
	);

	if (ImGuiInterface::BeginTabBarBool(DebugContext::ImGuiDebugger::WorkspaceWindow::kTabBarName))
	{
		if (ImGuiInterface::BeginTabItemBool("Input"))
		{
			//選択中のアクションが存在しなくなっていたら選択を解除する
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
	if (selectedActionName.empty()) return;
	
	auto const& actions = mappedInput_.WatchAllCreatedActions();
	
	//選択中のアクションが存在しなければ選択を解除する
	if (std::find(actions.begin(), actions.end(), selectedActionName) == actions.end())
	{
		selectedActionName.clear();
		ClearStagedInputs();
	}
}

void InputContext::FrontlineSystems::InputMappingManager::CreateAction(MappedInput& mappedInput_)
{
	//これ見よがしにセーブボタンを露出
	if (FileHandler::IsDirty(sceneName))
	{
		if (ImGuiInterface::Button("Save"))
		{
			FileHandler::Save(sceneName);
		}
	}

	//アクションの追加
	ImGuiInterface::TextDisabled("Action Name: ");
	ImGuiInterface::SameLine();
	ImGuiInterface::InputText("##ActionName", newActionName);
	
	ImGuiInterface::SameLine();
	
	if (ImGuiInterface::Button("Add") && !newActionName.empty())
	{
		mappedInput_.CreateAction(newActionName);
		newActionName.clear();
		//ジェーソンデータに書き込む。まだファイルに書き出していない
		FileHandler::WriteIn(sceneName, mappedInput_);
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
			//DeleteActionは一覧の要素そのものを消す
			std::string const deleteName = action;
			mappedInput_.DeleteAction(deleteName);
			
			//ジェーソンデータに書き込む。まだファイルに書き出していない
			FileHandler::WriteIn(sceneName, mappedInput_);

			if (selectedActionName == deleteName)
			{
				selectedActionName.clear();
				ClearStagedInputs();
			}

			break;
		}

		ImGuiInterface::SameLine();
		
		if (ImGuiInterface::Button(("Select##" + action).c_str()))
		{
			//別のアクションに切り替えたら作成中の同時押しは破棄する
			if (selectedActionName != action) ClearStagedInputs();
			
			selectedActionName = action;
		}

		//選択中です表記
		if (action == selectedActionName)
		{
			ImGuiInterface::SameLine();
			ImGuiInterface::TextColored(ImGuiInterface::Color<ImGuiInterface::kYellow>(), "<- selected");
		}
	}
}

void InputContext::FrontlineSystems::InputMappingManager::MapAction(MappedInput& mappedInput_)
{
	//これ見よがしにセーブボタンを露出
	if (FileHandler::IsDirty(sceneName))
	{
		if (ImGuiInterface::Button("Save"))
		{
			FileHandler::Save(sceneName);
		}
	}

	if (selectedActionName.empty())
	{
		ImGuiInterface::TextDisabled("Select an action in CreateAction tab");
		return;
	}

	ImGuiInterface::TextColoredFormatable
	(
		ImGuiInterface::Color<ImGuiInterface::kGreen>(),
		"Selected Action: \"%s\"",
		selectedActionName.c_str()
	);

	//入力デバイスの選択
	for (int i{};i < InputDeviceType::kCount;++i)
	{
		auto const nameCnv = "[" + InputDeviceName(InputDeviceType(i)) + "]";
		if (ImGuiInterface::RadioButtonBool(nameCnv.c_str(), i, (int)selectedDevice))
		{
			selectedDevice = InputDeviceType(i);
		}
		if (i == 0) ImGuiInterface::SameLine();

	}

	ImGuiInterface::Separator();
	
	//キーボード
	if (selectedDevice == kKeyBoard)
	{
		//作成中の同時押しの表示と確定
		ShowStagedInputs<KeyType>(mappedInput_, stagedKeyInputs, "Key");
		ImGuiInterface::Separator();
		
		//ボタンの検知方法
		for (UINT i{}; i < (UINT)InputDetection::kCount; ++i)
		{
			if (i != 0) ImGuiInterface::SameLine();

			if (ImGuiInterface::RadioButtonBool(DetectionName(InputDetection(i)).c_str(), (int)i, (int)selectedDetection))
			{
				selectedDetection = InputDetection(i);
			}
		}

		auto const& keyTypes = WatchAllKeyTypes();
		for (UINT i{}; i < keyTypes.size(); ++i)
		{
			auto const key = keyTypes[i];
			auto const& name = KeyNameTable(key);
			
			if (i % kNumColumns != 0) ImGuiInterface::SameLine();
			
			//選択中のキーと入力検知方法は入力のまとまりに追加される。確定するまでマッピングされない
			if (ImGuiInterface::Button((name + "##Key").c_str()))
			{
				StageInput<KeyType>(stagedKeyInputs, key);
			}
		}
	}
	else
	{
		//ゲームパッド
		ImGuiInterface::Text("GamePad Buttons");
		
		ShowStagedInputs<PadButton>(mappedInput_, stagedPadInputs, "Pad");
		ImGuiInterface::Separator();
		
		//ボタンの検知方法
		for (UINT i{}; i < (UINT)InputDetection::kCount; ++i)
		{
			if (i != 0) ImGuiInterface::SameLine();

			if (ImGuiInterface::RadioButtonBool(DetectionName(InputDetection(i)).c_str(), (int)i, (int)selectedDetection))
			{
				selectedDetection = InputDetection(i);
			}
		}

		auto const& padButtons = WatchAllPadButtons();
		for (UINT i{}; i < padButtons.size(); ++i)
		{
			auto const button = padButtons[i];
			auto const& name = PadButtonNameTable(button);
			
			if (i % kNumColumns != 0) ImGuiInterface::SameLine();
			
			if (ImGuiInterface::Button((name + "##Pad").c_str()))
			{
				StageInput<PadButton>(stagedPadInputs, button);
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
		ImGuiInterface::TextDisabled("No Actions have been Created yet");
		return;
	}

	//これ見よがしにセーブボタンを露出
	if (FileHandler::IsDirty(sceneName))
	{
		if (ImGuiInterface::Button("Save"))
		{
			FileHandler::Save(sceneName);
		}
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
		ImGuiInterface::BeginColumns("##actionsColum", 3);
		
		std::string actionNameCnv = "\"" + actionName + "\"";
		
		ImGuiInterface::TextColored
		(
			{ ImGuiInterface::Color<ImGuiInterface::kGreen>() },
			actionNameCnv.c_str()
		);

		ImGuiInterface::NextColumn();
		
		//キーボード
		ShowMappedInputs<KeyType>(mappedInput_, actionName, keyMap, "Key");
		
		ImGuiInterface::NextColumn();
		
		//ゲームパッド
		ShowMappedInputs<PadButton>(mappedInput_, actionName, padMap, "Pad");
		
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

std::string const& InputContext::FrontlineSystems::InputMappingManager::InputName(KeyType key_)const
{
	return KeyNameTable(key_);
}

std::string const& InputContext::FrontlineSystems::InputMappingManager::InputName(PadButton button_)const
{
	return PadButtonNameTable(button_);
}

template<typename InputType>
std::string InputContext::FrontlineSystems::InputMappingManager::CompositeLabel
(
	typename ActionInput<InputType>::Inputs const& inputs_
)const
{
	std::string label;
	for (UINT i{}; i < inputs_.size(); ++i)
	{
		if (i != 0) label += " + ";
		label += InputName(inputs_[i].first) + "(" + DetectionName(inputs_[i].second) + ")";
	}
	return label;
}

template<typename InputType>
void InputContext::FrontlineSystems::InputMappingManager::StageInput
(
	typename ActionInput<InputType>::Inputs& staged_,
	InputType input_
)const
{
	for (auto& staged : staged_)
	{
		//同じキーが既にあれば検知方法だけ差し替える
		if (staged.first == input_)
		{
			staged.second = selectedDetection;
			return;
		}
	}
	staged_.emplace_back(input_, selectedDetection);
}

template<typename InputType>
void InputContext::FrontlineSystems::InputMappingManager::ShowStagedInputs
(
	MappedInput& mappedInput_,
	typename ActionInput<InputType>::Inputs& staged_,
	std::string const& idSuffix_
)
{

	if (!staged_.empty())
	{
		if (ImGuiInterface::Button(("Confirm##" + idSuffix_).c_str()))
		{
			mappedInput_.MapInput<InputType>(staged_, selectedActionName);
			staged_.clear();

			//ジェーソンデータに書き込む。まだファイルに書き出していない
			FileHandler::WriteIn(sceneName, mappedInput_);
		}

		ImGuiInterface::SameLine();
		if (ImGuiInterface::Button(("Clear##" + idSuffix_).c_str()))
		{
			staged_.clear();
		}
	}

	auto const label = CompositeLabel<InputType>(staged_);

	ImGuiInterface::TextColoredFormatable
	(
		ImGuiInterface::Color<ImGuiInterface::kYellow>(),
		"Composite: %s",
		label.c_str()
	);

}

template<typename InputType>
void InputContext::FrontlineSystems::InputMappingManager::ShowMappedInputs
(
	MappedInput& mappedInput_,
	std::string const& actionName_,
	typename ActionInput<InputType>::ActionToInputsMap const& actionToInputs_,
	std::string const& idPrefix_
)
{
	//actionName_で検索してなかったらリターン
	auto itr = actionToInputs_.find(actionName_);
	if (itr == actionToInputs_.end()) return;
	
	//マッピングしたアクションの詳細を表示する。ここでUnMappingをできるように
	for (auto const& inputs : itr->second)
	{
		auto const label = CompositeLabel<InputType>(inputs);
		
		ImGuiInterface::TextColored
		(
			ImGuiInterface::Color<ImGuiInterface::kYellow>(),
			label.c_str()
		);

		ImGuiInterface::SameLine();
				
		std::string const buttonID = "UnMap##" + idPrefix_ + actionName_ + label;
		
		if (ImGuiInterface::Button(buttonID.c_str()))
		{
			mappedInput_.UnMapInput<InputType>(inputs, actionName_);
			break;
		}
	}
}

void InputContext::FrontlineSystems::InputMappingManager::ClearStagedInputs()
{
	stagedKeyInputs.clear();
	stagedPadInputs.clear();
}
