#pragma once
#include "../ImGuiDebugger.h"


class DebugContext::ImGuiDebugger::HierarchyWindow
{
public:

	//各種証明
	struct GameObjectContextProof;
	struct CameraContextProof;

	HierarchyWindow(NexusFieldProof proof_);

	//ヒエラルキーウィンドウの表示。セレクトした対象のタグとその名前を返す
	std::pair<HierarchyDealClasses,std::string const*> Show();
	
	//アクティブリストへの追加
	template<typename ProofType>
	void AddToActiveList(AgentKey key_, ProofType proof_, std::string const& name_)
	{
		activeListArr[UINT(ProofTypeTraits<ProofType>::kTag)].emplace_back(&name_);
	}

	//非アクティブリストへの追加
	template<typename ProofType>
	void AddToInActiveList(AgentKey key_, ProofType proof_, std::string const& name_)
	{
		inActiveListArr[UINT(ProofTypeTraits<ProofType>::kTag)].emplace_back(&name_);
	}

private:

	template<HierarchyDealClasses tag>
	struct TagTraits;

	//Proofからタグへ
	template<typename ProofType>
	struct ProofTypeTraits;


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
	char const* kActiveListWindowName	= "[ Active ]";
	char const* kInActiveListWindowName	= "[ InActive ]";
	static float constexpr kChildWIndowHeight = 280.0f;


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
struct DebugContext::ImGuiDebugger::HierarchyWindow::ProofTypeTraits<DebugContext::ImGuiDebugger::HierarchyWindow::GameObjectContextProof>
{
	static constexpr HierarchyDealClasses kTag = HierarchyDealClasses::kGameObject;
};
template<>
struct DebugContext::ImGuiDebugger::HierarchyWindow::ProofTypeTraits<DebugContext::ImGuiDebugger::HierarchyWindow::CameraContextProof>
{
	static constexpr HierarchyDealClasses kTag = HierarchyDealClasses::kCamera;
};
