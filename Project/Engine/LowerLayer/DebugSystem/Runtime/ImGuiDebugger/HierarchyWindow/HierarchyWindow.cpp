
#include "PreCompileHeader.h"
#include "HierarchyWindow.h"

#include "../ImGuiInterface/ImGuiInterface.h"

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

std::pair<DebugContext::ImGuiDebugger::HierarchyDealClasses,std::string const*>
DebugContext::ImGuiDebugger::HierarchyWindow::Show()
{
    std::pair<HierarchyDealClasses, std::string const*> currentSelect;

#ifndef NDEBUG

    ImGuiInterface::SetNextWindowSize
    (
        ImGuiLayout::kHierarchyWindowRateX,
        ImGuiLayout::kHierarchyWindowRateY
    );

    ImGuiInterface::SetNextWindowPos
    (
        ImGuiLayout::kHierarchyWindowPosX,
        ImGuiLayout::kHierarchyWindowPosY
    );

    ImGuiInterface::Window window
    (
        kHierarchyWindowName,
        ImGuiInterface::WindowAttach::kNoMove     |
        ImGuiInterface::WindowAttach::kNoCollapse |
        ImGuiInterface::WindowAttach::kNoResize
    );


    //出力するリスト種を変更する
    ChangeShowList();

    ImGuiInterface::Separator();

    //リストを表示する
    ShowList(currentSelect);

    //リストをクリアする
    ClearNameLists();

    ErrorMessageOutput::Assert::DetectError
    (
        callChecker == HierarchyDealClasses::kCount,
        "なにかがクリアされてない(エンジン)",
        fileName
    );

    callChecker = HierarchyDealClasses(0);

#endif

    return currentSelect;
}

void DebugContext::ImGuiDebugger::HierarchyWindow::ChangeShowList()
{

    ChangeRadioButton<HierarchyDealClasses::kGameObject>();

    ImGuiInterface::SameLine();

    ChangeRadioButton<HierarchyDealClasses::kCamera>();
}

void DebugContext::ImGuiDebugger::HierarchyWindow::ShowList
(
    std::pair<HierarchyDealClasses, std::string const*>& curSelect_
)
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
    if (ImGuiInterface::RadioButtonBool(TagTraits<tag>::kName,(UINT)radioButton,(UINT)tag))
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
    //ラジオボタンで選択されていなければリターン
    if (radioButton != tag)
    {
        return;
    }

    //アクティブリストの表示
    auto const& dstActiveList = activeListArr.at((UINT)tag);

    ImGuiInterface::TextColoredFormatable
    (
        ImGuiInterface::Color<ImGuiInterface::kGreen>(),
        "%s (%zu)",
        kActiveListWindowName,
        dstActiveList.size()
    );

    ImGuiInterface::BeginChild
    (
        "##ActiveList",
        0.0f,
        kChildWIndowHeight
    );

    if (dstActiveList.empty())
    {
        ImGuiInterface::Text("None....");
    }
    else
    {
        for (auto const* name_ : dstActiveList)
        {
            if (ImGuiInterface::SelectableBool(name_->c_str()))
            {
                curSelect_.first = tag;
                curSelect_.second = name_;
            }
        }
    }

    ImGuiInterface::EndChild();

    ImGuiInterface::Separator();

    //非アクティブリストの表示
    auto const& dstInActiveList = inActiveListArr.at((UINT)tag);

    ImGuiInterface::TextColoredFormatable
    (
        ImGuiInterface::Color<ImGuiInterface::kRed>(),
        "%s (%zu)",
        kInActiveListWindowName,
        dstInActiveList.size()
    );

    ImGuiInterface::BeginChild
    (
        "##InactiveList",
        0.0f,
        kChildWIndowHeight
    );

    if (dstInActiveList.empty())
    {
        ImGuiInterface::TextDisabled("None....");
    }
    else
    {
        for (auto const* name_ : dstInActiveList)
        {
            if (ImGuiInterface::SelectableBool(name_->c_str()))
            {
                curSelect_.first = tag;
                curSelect_.second = name_;
            }
        }
    }

    ImGuiInterface::EndChild();
}


template
void DebugContext::ImGuiDebugger::HierarchyWindow::ShowChildWindow<DebugContext::ImGuiDebugger::HierarchyDealClasses::kGameObject>
(
    std::pair<HierarchyDealClasses, std::string const*>& curSelect_
);
template
void DebugContext::ImGuiDebugger::HierarchyWindow::ShowChildWindow<DebugContext::ImGuiDebugger::HierarchyDealClasses::kCamera>
(
    std::pair<HierarchyDealClasses, std::string const*>& curSelect_
);


template
void DebugContext::ImGuiDebugger::HierarchyWindow::ChangeRadioButton<DebugContext::ImGuiDebugger::HierarchyDealClasses::kGameObject>();
template
void DebugContext::ImGuiDebugger::HierarchyWindow::ChangeRadioButton<DebugContext::ImGuiDebugger::HierarchyDealClasses::kCamera>();
