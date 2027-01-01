#include "PreCompileHeader.h"
#include "ImGuiInterface.h"
#include "../ImGuiInclude.h"


//外部
#include "../../../../Math/Vector/Vector3.h"
#include "../../../../Math/Vector/Vector4.h"
#include "../../../../Math/Matrix/Matrix4x4.h"



namespace
{
	auto const fileName = "ImGuiInterface.cpp";
}

ImGuiInterface::Window::Window
(
	char const* name_, 
	WindowAttach attach_,
	bool* open_ 
)	
{
#ifndef NDEBUG

	//attachFlagsResultをもとにImGui::Beginを呼ぶ
	visible = ImGui::Begin
	(
		name_,
		open_,
		ImGuiWindowFlags(ConvertAttachFlagsToImGuiStyle(attach_))
	);

	//デバッグ用に
	curWindowName = name_;

#endif

}

int ImGuiInterface::ConvertAttachFlagsToImGuiStyle(WindowAttach flags_)
{
#ifndef NDEBUG

	ImGuiWindowFlags flags{};

	if ((int)flags_ & (int)WindowAttach::kAddMenuBar)	flags |= ImGuiWindowFlags_MenuBar;
	if ((int)flags_ & (int)WindowAttach::kNoMove)		flags |= ImGuiWindowFlags_NoMove;
	if ((int)flags_ & (int)WindowAttach::kNoCollapse)	flags |= ImGuiWindowFlags_NoCollapse;
	if ((int)flags_ & (int)WindowAttach::kNoResize)		flags |= ImGuiWindowFlags_NoResize;
	if ((int)flags_ & (int)WindowAttach::kNoTitleBar)	flags |= ImGuiWindowFlags_NoTitleBar;
	if ((int)flags_ & (int)WindowAttach::kNoScrollbar)	flags |= ImGuiWindowFlags_NoScrollbar;
	if ((int)flags_ & (int)WindowAttach::kAutoResize)	flags |= ImGuiWindowFlags_AlwaysAutoResize;

	return flags;

#else

	return 0;

#endif

}

ImGuiInterface::Window::~Window()
{
#ifndef NDEBUG

	if(ProjectConfig::Debug::kEnableImGuiCallCheck) Debug();

	ImGui::End();

#endif
}

void ImGuiInterface::Debug()
{
	ErrorMessageOutput::Assert::DetectError
	(
		treeNodeCnt == 0,
		curWindowName + "でImGuiInterface::TreePop()呼び足りない",
		fileName
	);

	ErrorMessageOutput::Assert::DetectError
	(
		childCnt == 0,
		curWindowName + "でImGuiInterface::EndChild()呼び足りない",
		fileName
	);

	ErrorMessageOutput::Assert::DetectError
	(
		menuCnt == 0,
		curWindowName + "でImGuiInterface::EndMenu()呼び足りない",
		fileName
	);

	ErrorMessageOutput::Assert::DetectError
	(
		tabBarCnt == 0,
		curWindowName + "でImGuiInterface::EndTabBar()呼び足りない",
		fileName
	);

	ErrorMessageOutput::Assert::DetectError
	(
		tabItemCnt == 0,
		curWindowName + "でImGuiInterface::EndTabItem()呼び足りない",
		fileName
	);

	ErrorMessageOutput::Assert::DetectError
	(
		columnsCnt == 0,
		curWindowName + "でImGuiInterface::EndColumns()呼び足りない",
		fileName
	);
}


void ImGuiInterface::TextFormatable(char const* fmt_, ...)
{
#ifndef NDEBUG

	va_list args;
	va_start(args, fmt_);
	ImGui::TextV(fmt_, args);
	va_end(args);

#endif
}

void ImGuiInterface::Text(char const* text_)
{
#ifndef NDEBUG

	ImGui::TextUnformatted(text_);

#endif

}

void ImGuiInterface::TextDisabled(char const* text_)
{
#ifndef NDEBUG

	ImGui::TextDisabled("%s", text_);

#endif

}



void ImGuiInterface::Separator()
{
#ifndef NDEBUG

	ImGui::Separator();

#endif
}

bool ImGuiInterface::Button(char const* label_)
{
#ifndef NDEBUG

	return ImGui::Button(label_);


#else

	return {};

#endif
}

void ImGuiInterface::Checkbox(char const* label_, bool& value_)
{
#ifndef NDEBUG

	ImGui::Checkbox(label_, &value_);

#endif
}

template<>
bool ImGuiInterface::Slider(char const* label_, int& value_, int min_, int max_)
{
#ifndef NDEBUG

	return ImGui::SliderInt(label_, &value_, min_, max_);

#else

	return false;

#endif

}

template<>
bool ImGuiInterface::Slider(char const* label_, float& value_, float min_, float max_)
{
#ifndef NDEBUG

	return ImGui::SliderFloat(label_, &value_, min_, max_);

#else

	return false;

#endif

}

void ImGuiInterface::DragVector3(char const* label_, Vector3& vec3_, float speed_)
{
#ifndef NDEBUG

	ImGui::DragFloat3(label_, &vec3_.data.x, speed_);

#endif

}

void ImGuiInterface::OutputMatrix4x4(char const* label_, Matrix4x4 const& matrix4x4_)
{
#ifndef NDEBUG

	if (ImGuiInterface::TreeNodeBool(label_))
	{
		ImGuiInterface::Separator();

		for (int i = 0; i < 4; ++i)
		{
			ImGuiInterface::TextFormatable
			(
				"%.2f, %.2f, %.2f, %.2f",
				matrix4x4_.data.m[i][0],
				matrix4x4_.data.m[i][1],
				matrix4x4_.data.m[i][2],
				matrix4x4_.data.m[i][3]
			);
		}

		ImGuiInterface::Separator();

		ImGuiInterface::TreePop();
	}
#endif

}

void ImGuiInterface::BeginColumns(char const* label_, int numColumns_, bool border_)
{
#ifndef NDEBUG

	if (ProjectConfig::Debug::kEnableImGuiCallCheck)
	{
		ErrorMessageOutput::Assert::DetectError
		(
			numColumns_ >= 2,
			curWindowName + "BeginColumns()の列数は2以上にしてくれ",
			fileName
		);
		ErrorMessageOutput::Assert::DetectError
		(
			columnsCnt == 0,
			curWindowName + "BeginColumns()は入れ子にできない",
			fileName
		);
	}

	columnsCnt++;
	ImGui::Columns(numColumns_, label_, border_);

#endif
}

void ImGuiInterface::NextColumn()
{

#ifndef NDEBUG

	if (ProjectConfig::Debug::kEnableImGuiCallCheck)
	{
		ErrorMessageOutput::Assert::DetectError
		(
			columnsCnt > 0,
			curWindowName + "NextColumn()はBeginColumns()の中で呼んでくれ",
			fileName
		);
	}

	ImGui::NextColumn();

#endif
}

void ImGuiInterface::PlotLines
(
	char const* label_,
	float const* values_,
	int numValues_,
	int offset_,
	char const* overlayText_,
	float scaleMin_,
	float scaleMax_,
	float width_,
	float height_
)
{
#ifndef NDEBUG

	if (ProjectConfig::Debug::kEnableImGuiCallCheck)
	{
		ErrorMessageOutput::Assert::DetectError
		(
			numValues_ <= 0 || values_ != nullptr,
			curWindowName + "PlotLines()に値の配列が渡されていない",
			fileName
		);
		ErrorMessageOutput::Assert::DetectError
		(
			numValues_ <= 0 || (offset_ >= 0 && offset_ < numValues_),
			curWindowName + "PlotLines()のオフセットが範囲外",
			fileName
		);
	}

	ImGui::PlotLines
	(
		label_,
		values_,
		numValues_,
		offset_,
		overlayText_,
		scaleMin_,
		scaleMax_,
		ImVec2(width_, height_)
	);

#endif
}

void ImGuiInterface::AlwaysFocus()
{
#ifndef NDEBUG

	ImGui::BringWindowToDisplayFront(ImGui::GetCurrentWindow());

#endif

}

void ImGuiInterface::EndColumns()
{
#ifndef NDEBUG

	if (ProjectConfig::Debug::kEnableImGuiCallCheck)
	{
		ErrorMessageOutput::Assert::DetectError
		(
			columnsCnt > 0,
			curWindowName + "EndColumns()過剰呼び出し",
			fileName
		);
	}

	columnsCnt--;
	ImGui::Columns(1);

#endif
}

void ImGuiInterface::ColorEdit4(char const* label_, Vector4<float>& vec4_)
{

#ifndef NDEBUG

	ImGui::ColorEdit4(label_, &vec4_.x);

#endif
}

void ImGuiInterface::ColorEdit3(char const* label_, Vector3& vec3_)
{
#ifndef NDEBUG

	Vector4<float> col{ vec3_.data.x, vec3_.data.y, vec3_.data.z, 1.0f };
	ImGuiInterface::ColorEdit4(label_, col);
	vec3_ = { col.x, col.y, col.z };

#endif

}


void ImGuiInterface::SameLine()
{

#ifndef NDEBUG

	ImGui::SameLine();

#endif

}

void ImGuiInterface::Spacing()
{
#ifndef NDEBUG

	ImGui::Spacing();

#endif

}

bool ImGuiInterface::RadioButtonBool(char const* label_, int value_ , int dst_)
{

#ifndef NDEBUG

	return ImGui::RadioButton(label_, value_ == dst_);

#else

	return false;

#endif

}

bool ImGuiInterface::TreeNodeBool(char const* label_)
{

#ifndef NDEBUG

	bool isOpened = ImGui::TreeNode(label_);
	treeNodeCnt += isOpened;
	
	return isOpened;

#else

	return true;

#endif

}


void ImGuiInterface::TreePop()
{
#ifndef NDEBUG

	if (ProjectConfig::Debug::kEnableImGuiCallCheck)
	{
		ErrorMessageOutput::Assert::DetectError
		(
			treeNodeCnt > 0,
			curWindowName + "TreePop()過剰呼び出し",
			fileName
		);
	}

	treeNodeCnt--;	

	ImGui::TreePop();

#endif

}

void ImGuiInterface::BeginChild(char const* label_, float width_, float height_)
{

#ifndef NDEBUG

	childCnt++;
	ImGui::BeginChild(label_, ImVec2(width_, height_), ImGuiChildFlags_Border);

#endif

}

void ImGuiInterface::EndChild()
{
#ifndef NDEBUG

	if (ProjectConfig::Debug::kEnableImGuiCallCheck)
	{
		ErrorMessageOutput::Assert::DetectError
		(
			childCnt > 0,
			curWindowName + "EndChild()過剰呼び出し",
			fileName
		);
	}

	childCnt--;
	ImGui::EndChild();

#endif

}

bool ImGuiInterface::IsScrollAtBottom()
{
#ifndef NDEBUG

	return ImGui::GetScrollY() >= ImGui::GetScrollMaxY();

#else

	return false;

#endif
}

void ImGuiInterface::ScrollToBottom()
{
#ifndef NDEBUG

	ImGui::SetScrollHereY(1.0f);

#endif
}

bool ImGuiInterface::BeginMenuBool(char const* label_)
{
#ifndef NDEBUG

	bool isOpened = ImGui::BeginMenu(label_);
	menuCnt += isOpened;

	return isOpened;

#else

	return false;

#endif

}

void ImGuiInterface::EndMenu()
{
#ifndef NDEBUG

	if (ProjectConfig::Debug::kEnableImGuiCallCheck)
	{
		ErrorMessageOutput::Assert::DetectError
		(
			menuCnt > 0,
			curWindowName + "EndMenu()過剰呼び出し",
			fileName
		);
	}

	menuCnt--;

	ImGui::EndMenu();

#endif

}

bool ImGuiInterface::MenuItemBool(char const* label_)
{

#ifndef NDEBUG

	return ImGui::MenuItem(label_);

#else

	return false;

#endif

}

void ImGuiInterface::SetNextWindowSize(float windowScaleX_, float windowScaleY_)
{
#ifndef NDEBUG

	ImGui::SetNextWindowSize
	(
		ImVec2
		(
			ProjectConfig::Window::Width() * windowScaleX_,
			ProjectConfig::Window::Height() * windowScaleY_
		)
	);

#endif

}

void ImGuiInterface::SetNextWindowPos(float stScaleX_, float stScaleY_)
{
#ifndef NDEBUG

	ImGui::SetNextWindowPos
	(
		ImVec2
		(
			(float)ProjectConfig::Window::Width() * stScaleX_,
			(float)ProjectConfig::Window::Height() * stScaleY_
		)
	);

#endif

}

void ImGuiInterface::Image(D3D12_GPU_DESCRIPTOR_HANDLE gpuHandle_, float sizeX_, float sizeY_)
{

#ifndef NDEBUG

	ImGui::Image
	(
		ImMapTextures(gpuHandle_.ptr),
		ImVec2(sizeX_, sizeY_)
	);

#endif

}

bool ImGuiInterface::ImageButton(char const* label_, D3D12_GPU_DESCRIPTOR_HANDLE gpuHandle_, float sizeX_, float sizeY_)
{

#ifndef NDEBUG

	return ImGui::ImageButton
	(
		label_,
		ImMapTextures(gpuHandle_.ptr),
		ImVec2(sizeX_, sizeY_)
	);

#else

	return false;

#endif

}

bool ImGuiInterface::SelectableBool(char const* label_, bool selected_)
{
#ifndef NDEBUG

	return ImGui::Selectable(label_, selected_);

#else

	return false;

#endif

}

void ImGuiInterface::BulletText(char const* text_)
{
#ifndef NDEBUG

	ImGui::BulletText("%s", text_);

#endif
}

void ImGuiInterface::TextColored(Vector4<float> const& vec4_, char const* text_)
{
#ifndef NDEBUG

	ImGui::TextColored
	(
		ImVec4(vec4_.x, vec4_.y, vec4_.z, vec4_.w),
		"%s",
		text_
	);
#endif
}

void ImGuiInterface::TextColoredFormatable(Vector4<float> const& vec4_, char const* fmt_, ...)
{
#ifndef NDEBUG

	va_list args;

	va_start(args, fmt_);
	ImGui::TextColoredV
	(
		ImVec4(vec4_.x, vec4_.y, vec4_.z, vec4_.w),
		fmt_,
		args
	);

	va_end(args);

#endif
}


bool ImGuiInterface::BeginTabBarBool(char const* label_)
{
#ifndef NDEBUG

	bool isOpened = ImGui::BeginTabBar(label_);
	tabBarCnt += isOpened;

	return isOpened;

#else

	return false;

#endif
}

void ImGuiInterface::EndTabBar()
{
#ifndef NDEBUG

	if (ProjectConfig::Debug::kEnableImGuiCallCheck)
	{
		ErrorMessageOutput::Assert::DetectError
		(
			tabBarCnt > 0,
			curWindowName + "EndTabBar()過剰呼び出し",
			fileName
		);
	}

	tabBarCnt--;

	ImGui::EndTabBar();

#endif
}
bool ImGuiInterface::BeginTabItemBool(char const* label_)
{
#ifndef NDEBUG

	if (ProjectConfig::Debug::kEnableImGuiCallCheck)
	{
		if (ProjectConfig::Debug::kEnableImGuiCallCheck)
		{
			ErrorMessageOutput::Assert::DetectError
			(
				tabBarCnt > 0,
				curWindowName + "BeginTabItemBool()はタブバーの中で呼んでくれ",
				fileName
			);
		}
	}

	bool isOpened = ImGui::BeginTabItem(label_);

	tabItemCnt += isOpened;

	return isOpened;

#else

	return false;

#endif
}

void ImGuiInterface::EndTabItem()
{
#ifndef NDEBUG

	if (ProjectConfig::Debug::kEnableImGuiCallCheck)
	{
		ErrorMessageOutput::Assert::DetectError
		(
			tabItemCnt > 0,
			curWindowName + "EndTabItem()過剰呼び出し",
			fileName
		);
	}

	tabItemCnt--;

	ImGui::EndTabItem();

#endif
}

void ImGuiInterface::InputText(char const* label_, std::string& dst_)
{
#ifndef NDEBUG

	ImGui::InputText(label_, &dst_);

#endif

}


void ImGuiInterface::AddTriangleFilled
(
	Vector2 const& p1_,
	Vector2 const& p2_,
	Vector2 const& p3_,
	Vector4<UINT> const& color_
)
{
#ifndef NDEBUG

	ImU32 col = IM_COL32(color_.x, color_.y, color_.z, color_.w);

	ImGui::GetWindowDrawList()->AddTriangleFilled
	(
		ImVec2(p1_.x, p1_.y),
		ImVec2(p2_.x, p2_.y),
		ImVec2(p3_.x, p3_.y),
		ImU32(col)
	);

#endif
}

void ImGuiInterface::AddRectFilled
(
	Vector2 const& min_,
	Vector2 const& max_,
	Vector4<UINT> const& color_
)
{

#ifndef NDEBUG

	ImU32 col = IM_COL32(color_.x, color_.y, color_.z, color_.w);

	ImGui::GetWindowDrawList()->AddRectFilled
	(
		ImVec2(min_.x, min_.y),
		ImVec2(max_.x, max_.y),
		col
	);

#endif
}

Vector2 ImGuiInterface::GetContentRegionAvail()
{
#ifndef NDEBUG

	auto const& avail = ImGui::GetContentRegionAvail();

	return Vector2(avail.x, avail.y);

#else

	return {};

#endif
}

bool ImGuiInterface::InvisibleButton
(
	char const* id_,
	Vector2 const& size_
)
{

#ifndef NDEBUG

	return ImGui::InvisibleButton
	(
		id_,
		ImVec2(size_.x, size_.y)
	);

#else

	return false;

#endif
}

void ImGuiInterface::AddText
(
	Vector2 const& pos_,
	char const* text_,
	Vector4<UINT> const& color_
)
{
#ifndef NDEBUG

	ImU32 col = IM_COL32(color_.x, color_.y, color_.z, color_.w);

	ImGui::GetWindowDrawList()->AddText
	(
		ImVec2(pos_.x, pos_.y),
		ImU32(col),
		text_
	);

#endif
}

Vector2 ImGuiInterface::GetCursorScreenPos()
{
#ifndef NDEBUG

	auto const& pos = ImGui::GetCursorScreenPos();

	return Vector2(pos.x, pos.y);

#else

	return {};

#endif
}

bool ImGuiInterface::IsItemDeactivatedAfterEdit()
{
#ifndef NDEBUG

	return ImGui::IsItemDeactivatedAfterEdit();

#else

	return false;

#endif

}

bool ImGuiInterface::IsItemActive()
{
#ifndef NDEBUG

	return ImGui::IsItemActive();

#else

	return false;

#endif

}

