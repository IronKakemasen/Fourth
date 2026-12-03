#pragma once
#include "../ImGuiDebugger.h"


//ヒエラルキーウィンドウに表示できるクラスたち
class GameObjectBehavior;
class CameraBehavior;

class AllowedClass {};


class DebugContext::ImGuiDebugger::HierarchyWindow
{
public:

	HierarchyWindow(NexusFieldProof proof_);

	//ヒエラルキーウィンドウの表示。セレクトした対象のタグとその名前を返す
	std::pair<HierarchyDealClasses,std::string const*> Show();
	
	//アクティブリストへの追加
	template<typename DisplayClass>
	void AddToActiveList(AgentKey key_, std::string const& name_)
	{
		//このライセンスが作れないのなら、許可が無いということ
		DisplayLicence<DisplayClass>{};
		activeListArr[UINT(DisplayClassTraits<DisplayClass>::kTag)].emplace_back(&name_);
	}

	//非アクティブリストへの追加
	template<typename DisplayClass>
	void AddToInActiveList(AgentKey key_, std::string const& name_)
	{
		DisplayLicence<DisplayClass>{};
		inActiveListArr[UINT(DisplayClassTraits<DisplayClass>::kTag)].emplace_back(&name_);
	}

private:

	template<HierarchyDealClasses tag>
	struct TagTraits;

	//ヒエラルキーウィンドウに表示したいクラスからタグへ
	template<typename DisplayClass>
	struct DisplayClassTraits;

	//指定できるクラスを制限する。
	template<typename T>
	requires 
	(
		std::same_as<T, GameObjectBehavior> ||
		std::same_as<T, CameraBehavior> 
	)
	struct DisplayLicence{};

	//サイズ確保
	template<HierarchyDealClasses tag>
	void Reserve()
	{
		ErrorMessageOutput::Assert::DetectError
		(
			callChecker == tag,
			"Reserve()が正常に行われていない可能性がある(エンジン)",
			"HierarchyWindow.h"
		);

		UINT constexpr reserveSize = TagTraits<tag>::kListSize;

		activeListArr[UINT(tag)].reserve(reserveSize);
		inActiveListArr[UINT(tag)].reserve(reserveSize);

		callChecker = HierarchyDealClasses((UINT)callChecker + 1);

		Logger::Log("Reserved " + std::string(TagTraits<tag>::kName) + "Lists: " + std::to_string(reserveSize), "HierarchyWindow.h");
	}

	//クリア
	template<HierarchyDealClasses tag>
	void Clear()
	{
		ErrorMessageOutput::Assert::DetectError
		(
			callChecker == tag,
			"Clear()が正常に行われていない可能性がある(エンジン)",
			"HierarchyWindow.h"
		);

		activeListArr[UINT(tag)].clear();
		inActiveListArr[UINT(tag)].clear();

		callChecker = HierarchyDealClasses((UINT)callChecker + 1);
	}

	//ラジオボタンで表示するリスト種を切り替える
	void ChangeShowList();
	template<HierarchyDealClasses tag>
	void ChangeRadioButton();

	//子ウィンドウでリストを表示する
	template<HierarchyDealClasses tag>
	void ShowChildWindow(std::pair<HierarchyDealClasses, std::string const*>& curSelect_);
	void ShowList(std::pair<HierarchyDealClasses, std::string const*>& curSelect_);

	//回収した名簿をクリアする
	void ClearNameLists();

	char const* kHierarchyWindowName	= "--- Hierarchy ---";
	char const* kActiveListWindowName	= "[Active]";
	char const* kInActiveListWindowName	= "[InActive]";
	static float constexpr kChildWIndowHeight = 278.5f;


	std::array<std::vector<std::string const*> ,UINT(HierarchyDealClasses::kCount)>  activeListArr;
	std::array<std::vector<std::string const*>, UINT(HierarchyDealClasses::kCount)>  inActiveListArr;

	//表示するリスト種を切り替えるためのラジオボタン
	HierarchyDealClasses radioButton = HierarchyDealClasses::kGameObject;

	//デバッグ用
	HierarchyDealClasses callChecker = HierarchyDealClasses(0);
};


template<>
struct DebugContext::ImGuiDebugger::HierarchyWindow::TagTraits<DebugContext::ImGuiDebugger::HierarchyDealClasses::kGameObject>
{
	static constexpr UINT kListSize = 1000;
	static inline char const* kName = "Obj";
};
template<>
struct DebugContext::ImGuiDebugger::HierarchyWindow::TagTraits<DebugContext::ImGuiDebugger::HierarchyDealClasses::kCamera>
{
	static constexpr UINT kListSize = 10;
	static inline char const* kName = "Camera";
};

/////////////////////////////////////////////////////////////////////////////////////////////////
template<>
struct DebugContext::ImGuiDebugger::HierarchyWindow::DisplayClassTraits<GameObjectBehavior>
{
	static constexpr HierarchyDealClasses kTag = HierarchyDealClasses::kGameObject;
};
template<>
struct DebugContext::ImGuiDebugger::HierarchyWindow::DisplayClassTraits<CameraBehavior>
{
	static constexpr HierarchyDealClasses kTag = HierarchyDealClasses::kCamera;
};
