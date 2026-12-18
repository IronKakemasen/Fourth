#pragma once
#include "../ImGuiDebugger.h"
#include "../ImGuiInterface/ImGuiInterface.h"

class GameObjectBehavior;
class CameraBehavior;
struct SoundDataAI;

class DebugContext::ImGuiDebugger::InspectorWindow
{
public:

	InspectorWindow(NexusFieldProof proof_);

	void Show(std::pair<InspectorDealClasses, std::string> const& currentSelectTagName_);

	//他クラスでインスペクターウィンドウ設定の共有のため
	static inline char const* kWindowName = "--- Inspector ---";
	static constexpr ImGuiInterface::WindowAttach kWindowAttach = ImGuiInterface::WindowAttach::kNoCollapse | ImGuiInterface::WindowAttach::kNoResize | ImGuiInterface::WindowAttach::kNoMove;

	//指定したクラスが選択されているのなら名前が帰ってくる
	template<typename ClassType>
	std::string WatchCurSelectName(AgentKey key_)
	{
		//現在選択しているクラスのタグと一致している場合は名前が帰ってくる
		if (curSelectTagName.first == DisplayClassTraits<ClassType>::kTag)
		{
			return curSelectTagName.second;
		}

		return "";
	}

private:

	//ヒエラルキーウィンドウに表示したいクラスからタグへ
	template<typename DisplayClass>
	struct DisplayClassTraits;

	char const* NameTable(InspectorDealClasses type_)const;

	std::pair<InspectorDealClasses, std::string> curSelectTagName;

};


template<>
struct DebugContext::ImGuiDebugger::InspectorWindow::DisplayClassTraits<GameObjectBehavior>
{
	static constexpr InspectorDealClasses kTag = InspectorDealClasses::kGameObject;
};

template<>
struct DebugContext::ImGuiDebugger::InspectorWindow::DisplayClassTraits<CameraBehavior>
{
	static constexpr InspectorDealClasses kTag = InspectorDealClasses::kCamera;
};

template<>
struct DebugContext::ImGuiDebugger::InspectorWindow::DisplayClassTraits<SoundDataAI>
{
	static constexpr InspectorDealClasses kTag = InspectorDealClasses::kSound;
};




