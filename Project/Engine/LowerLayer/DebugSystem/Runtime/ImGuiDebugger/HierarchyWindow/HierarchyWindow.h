#pragma once
#include "../ImGuiDebugger.h"

//外部
#include "../../../../../../Assets/Shared/StructuredBufferLightData.h"

//ヒエラルキーウィンドウに表示できるクラスたち
class GameObjectBehavior;
class CameraBehavior;
class Model;
template<Light::Type type>
class LightBehavior;


//ヒエラルキーウィンドウに表示できるクラスのコンセプト
template<typename T>
concept DisplayableClass =
std::same_as<T, GameObjectBehavior> ||
std::same_as<T, Model> ||
std::same_as<T, LightBehavior<Light::Type::kDirectionalLight>> ||
std::same_as<T, LightBehavior<Light::Type::kPointLight>> ||
std::same_as<T, LightBehavior<Light::Type::kSpotLight>>  ||
std::same_as<T, LightBehavior<Light::Type::kRectLight>>  ||
std::same_as<T, CameraBehavior>;

class DebugContext::ImGuiDebugger::HierarchyWindow
{
public:

	HierarchyWindow(NexusFieldProof proof_);

	//ヒエラルキーウィンドウの表示。セレクトした対象のタグとその名前を返す
	std::pair<HierarchyDealClasses,std::string const*> Show();
	
	//アクティブリストへの追加
	template<DisplayableClass T>
	void AddToActiveList(AgentKey key_, std::string const& name_)
	{
		if (radioButton != DisplayClassTraits<T>::kTag) return;
		activeListArr[UINT(DisplayClassTraits<T>::kTag)].emplace_back(&name_);
	}

	//非アクティブリストへの追加
	template<DisplayableClass T>
	void AddToInActiveList(AgentKey key_, std::string const& name_)
	{
		if (radioButton != DisplayClassTraits<T>::kTag) return;
		inActiveListArr[UINT(DisplayClassTraits<T>::kTag)].emplace_back(&name_);
	}

private:

	template<HierarchyDealClasses tag>
	struct TagTraits;

	//ヒエラルキーウィンドウに表示したいクラスからタグへ
	template<typename DisplayClass>
	struct DisplayClassTraits;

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
	char const* kActiveListWindowName	= "    [Active]";
	char const* kInActiveListWindowName	= "   [InActive]";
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
	static constexpr UINT kListSize = 150;
	static inline char const* kName = "Obj";
};
template<>
struct DebugContext::ImGuiDebugger::HierarchyWindow::TagTraits<DebugContext::ImGuiDebugger::HierarchyDealClasses::kCamera>
{
	static constexpr UINT kListSize = 8;
	static inline char const* kName = "Camera";
};
template<>
struct DebugContext::ImGuiDebugger::HierarchyWindow::TagTraits<DebugContext::ImGuiDebugger::HierarchyDealClasses::kModel>
{
	static constexpr UINT kListSize = 100;
	static inline char const* kName = "Model";
};

template<>
struct DebugContext::ImGuiDebugger::HierarchyWindow::TagTraits<DebugContext::ImGuiDebugger::HierarchyDealClasses::kLight>
{
	static constexpr UINT kListSize = 40;
	static inline char const* kName = "Light";
};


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
template<>
struct DebugContext::ImGuiDebugger::HierarchyWindow::DisplayClassTraits<Model>
{
	static constexpr HierarchyDealClasses kTag = HierarchyDealClasses::kModel;
};
template<>
struct DebugContext::ImGuiDebugger::HierarchyWindow::DisplayClassTraits<LightBehavior<Light::Type::kDirectionalLight>>
{
	static constexpr HierarchyDealClasses kTag = HierarchyDealClasses::kLight;
};
template<>
struct DebugContext::ImGuiDebugger::HierarchyWindow::DisplayClassTraits<LightBehavior<Light::Type::kPointLight>>
{
	static constexpr HierarchyDealClasses kTag = HierarchyDealClasses::kLight;
};
template<>
struct DebugContext::ImGuiDebugger::HierarchyWindow::DisplayClassTraits<LightBehavior<Light::Type::kSpotLight>>
{
	static constexpr HierarchyDealClasses kTag = HierarchyDealClasses::kLight;
};
template<>
struct DebugContext::ImGuiDebugger::HierarchyWindow::DisplayClassTraits<LightBehavior<Light::Type::kRectLight>>
{
	static constexpr HierarchyDealClasses kTag = HierarchyDealClasses::kLight;
};
