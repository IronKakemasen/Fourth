#include "PreCompileHeader.h"
#include "HierarchyWindow.h"

#include "ImGuiInterface.h"

using namespace ProjectConfig::Debug;

namespace
{
	auto const fileName = "HierarchyWindow.cpp";
}

DebugContext::ImGuiDebugger::HierarchyWindow::HierarchyWindow(NexusFieldProof proof_)
{
#ifndef NDEBUG

	Reserve<HierarchyDealClasses::kGameObject>();
	Reserve<HierarchyDealClasses::kCamera>();


	ErrorMessageOutput::Assert::DetectError
	(
		callChecker == HierarchyDealClasses::kCount,
		"なにかがリザーブされてない(エンジン)",
		fileName
	);

	callChecker = HierarchyDealClasses(0);
#endif
}

std::pair<DebugContext::ImGuiDebugger::HierarchyDealClasses, std::string const*> 
DebugContext::ImGuiDebugger::HierarchyWindow::Show()
{
	std::pair<HierarchyDealClasses, std::string const*> currentSelect;

#ifndef NDEBUG

	//ウィンドウのサイズと位置を指定
	ImGuiInterface::SetNextWindowSize(ImGuiLayout::kHierarchyWindowRateX, ImGuiLayout::kHierarchyWindowRateY);
	ImGuiInterface::SetNextWindowPos(ImGuiLayout::kHierarchyWindowPosX, ImGuiLayout::kHierarchyWindowPosY);

	ImGuiInterface::Window window
	(
		kHierarchyWindowName,
		ImGuiInterface::WindowAttach::kNoMove	  |
		ImGuiInterface::WindowAttach::kNoCollapse |
		ImGuiInterface::WindowAttach::kNoResize
	);

	//ラジオボタンで表示するリスト種を選択する
	ChangeShowList();

	//一覧表示
	ShowList(currentSelect);

	//リストのクリア
	ClearNameLists();


	ErrorMessageOutput::Assert::DetectError
	(
		callChecker == HierarchyDealClasses::kCount,
		"なにかがリザーブされてない(エンジン)",
		fileName
	);

	callChecker = HierarchyDealClasses(0);

#endif // !NDEBUG

	return currentSelect;

}

void DebugContext::ImGuiDebugger::HierarchyWindow::ChangeShowList()
{
	if (ImGuiInterface::TreeNodeBool("Select"))
	{
		ChangeRadioButton<HierarchyDealClasses::kGameObject>();
		ChangeRadioButton<HierarchyDealClasses::kCamera>();

		ImGuiInterface::TreePop();
	}

}

void DebugContext::ImGuiDebugger::HierarchyWindow::ShowList(std::pair<HierarchyDealClasses, std::string const*>& curSelect_)
{
	ShowChildWindow<HierarchyDealClasses::kGameObject>(curSelect_);
	ShowChildWindow<HierarchyDealClasses::kCamera>(curSelect_);
}

void DebugContext::ImGuiDebugger::HierarchyWindow::ClearNameLists()
{
	Clear<HierarchyDealClasses::kGameObject>();
	Clear<HierarchyDealClasses::kCamera>();
}

template<DebugContext::ImGuiDebugger::HierarchyDealClasses tag>
void DebugContext::ImGuiDebugger::HierarchyWindow::ChangeRadioButton()
{
	if (ImGuiInterface::RadioButtonBool(TagTraits<tag>::kName, (UINT)radioButton, (UINT)tag))
	{
		radioButton = tag;
	}
}

template<DebugContext::ImGuiDebugger::HierarchyDealClasses tag>
void DebugContext::ImGuiDebugger::HierarchyWindow::ShowChildWindow
(
	std::pair<HierarchyDealClasses, std::string const*>& curSelect_
)
{
	//ラジオボタンで選択していなければリターン
	if (radioButton != tag) return;

	//まずはアクティブリストから
	ImGuiInterface::Text(kActiveListWindowName);
	ImGuiInterface::BeginChild(kActiveListWindowName, 0.0f, kChildWIndowHeight);

	auto const& dstActiveList = activeListArr.at((UINT)tag);

	for (auto const* name_ : dstActiveList)
	{
		//セレクトしていたらそのときのHierarchyDealClassesと名前を記録する
		if (ImGuiInterface::SelectableBool(name_->c_str()))
		{
			curSelect_.first = tag;
			curSelect_.second = name_;
		}
	}

	ImGuiInterface::EndChild();

	//アクティブ・非アクティブリスト子ウィンドウ間のスペース
	ImGuiInterface::Separator();
	ImGuiInterface::Separator();

	//次に非アクティブリスト
	ImGuiInterface::Text(kInActiveListWindowName);
	ImGuiInterface::BeginChild(kInActiveListWindowName, 0.0f, kChildWIndowHeight);

	auto const& dstInActiveList = inActiveListArr.at((UINT)tag);

	for (auto const* name_ : dstInActiveList)
	{
		if (ImGuiInterface::SelectableBool(name_->c_str()))
		{
			curSelect_.first = tag;
			curSelect_.second = name_;
		}
	}

	ImGuiInterface::EndChild();

}


template
void DebugContext::ImGuiDebugger::HierarchyWindow::ShowChildWindow < DebugContext::ImGuiDebugger::HierarchyDealClasses::kGameObject> 
(
	std::pair<HierarchyDealClasses, std::string const*>& curSelect_
);
template
void DebugContext::ImGuiDebugger::HierarchyWindow::ShowChildWindow < DebugContext::ImGuiDebugger::HierarchyDealClasses::kCamera>
(
	std::pair<HierarchyDealClasses, std::string const*>& curSelect_
);


template
void DebugContext::ImGuiDebugger::HierarchyWindow::ChangeRadioButton < DebugContext::ImGuiDebugger::HierarchyDealClasses::kGameObject>();
template
void DebugContext::ImGuiDebugger::HierarchyWindow::ChangeRadioButton < DebugContext::ImGuiDebugger::HierarchyDealClasses::kCamera>();
