#pragma once
#include "../ImGuiDebugger.h"


class DebugContext::ImGuiDebugger::HierarchyWindow
{
public:

	//各種証明
	struct GameObjectContextProof;

	//新しく追加したら、Traitsと呼び出しの追加などなど
	//といってもそんな種類はないはず
	enum class Tag
	{
		kGameObject,


		kCount
	};

	HierarchyWindow(NexusFieldProof proof_);

	//ヒエラルキーウィンドウの表示
	void Show();
	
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

	template<Tag tag>
	struct TagTraits;

	//Proofからタグへ
	template<typename ProofType>
	struct ProofTypeTraits;


	//サイズ確保
	template<Tag tag>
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

		callChecker = Tag((UINT)callChecker + 1);

		Logger::Log("Reserved " + std::string(TagTraits<tag>::kName) + "Lists: " + std::to_string(reserveSize), "HierarchyWindow.h");
	}

	//クリア
	template<Tag tag>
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

		callChecker = Tag((UINT)callChecker + 1);
	}

	//子ウィンドウでリストを表示する
	template<Tag tag>
	void ShowChildWindow();


	char const* kHierarchyWindowName	= "---Hierarchy---";
	char const* kActiveListWindowName	= "[ ActiveList ]";
	char const* kInActiveListWindowName	= "[ InActiveList ]";
	static float constexpr kChildWIndowHeight = 300.0f;


	std::array<std::vector<std::string const*> ,UINT(Tag::kCount)>  activeListArr;
	std::array<std::vector<std::string const*>, UINT(Tag::kCount)>  inActiveListArr;


	//デバッグ用
	Tag callChecker = Tag(0);
};


template<>
struct DebugContext::ImGuiDebugger::HierarchyWindow::TagTraits<DebugContext::ImGuiDebugger::HierarchyWindow::Tag::kGameObject>
{
	static constexpr UINT kListSize = 1000;
	static inline char const* kName = "GameObject";
};


/////////////////////////////////////////////////////////////////////////////////////////////////
template<>
struct DebugContext::ImGuiDebugger::HierarchyWindow::ProofTypeTraits<DebugContext::ImGuiDebugger::HierarchyWindow::GameObjectContextProof>
{
	static constexpr Tag kTag = Tag::kGameObject;
};
