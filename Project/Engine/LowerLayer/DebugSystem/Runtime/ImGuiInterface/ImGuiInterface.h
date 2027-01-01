#pragma once

//外部
#include "../../../../Math/Vector/Vector4.h"
#include "../../../../Math/Vector/Vector2.h"

struct Vector3;

template<typename T>
struct Vector4;

struct Matrix4x4;

class ImGuiInterface 
{

public:

	enum FavoriteColor
	{
		kRed,
		kWhite,
		kGreen,
		kYellow,
		kGray
	};


	ImGuiInterface() = delete;

	enum class WindowAttach:UINT
	{
		kNone		 = 0,
		kAddMenuBar  = 1 << 0,  
		kNoCollapse  = 1 << 1,  
		kNoMove		 = 1 << 2,  
		kNoResize	 = 1 << 3,
		kNoTitleBar  = 1 << 4,
		kNoScrollbar = 1 << 5,
		kAutoResize  = 1 << 6,

	};

	friend constexpr WindowAttach operator|(WindowAttach left_, WindowAttach right_)
	{
		return WindowAttach(UINT(left_) | UINT(right_));
	}

	class Window
	{
	public:

		Window
		(
			char const* name_,
			WindowAttach attach_ = WindowAttach::kNone,
			bool* open_ = nullptr
		);

		~Window();

		Window(Window const&) = delete;
		Window& operator=(Window const&) = delete;

		//ウィンドウがたたまれているかどうかなどを返すため
		explicit operator bool() const { return visible; }

	private:

		bool visible = false;
	};

	//フォーマット形式のテキスト出力
	static void TextFormatable(char const* fmt_, ...);
	//ただの文字列形式
	static void Text(char const* text_);
	//無効っぽい表示になる
	static void TextDisabled(char const* text_);
	//弾丸テキスト？先頭に・がつく
	static void BulletText(char const* text_);
	//カラーテキスト
	static void TextColored(Vector4<float> const& vec4_, char const* text_);
	//そのフォーマット形式
	static void TextColoredFormatable(Vector4<float> const& vec4_, char const* fmt_, ...);


	//ウィンドウサイズの指定
	//引数は画面に対する比率
	static void SetNextWindowSize(float windowScalex_, float windowScaleY_);
	//ウィンドウの位置指定
	static void SetNextWindowPos(float stScaleX_, float stScaleY_);


	//区切り線
	static void Separator();
	//横並び
	static void SameLine();
	//スペース
	static void Spacing();
	//列の分割を開始する。列数は2以上で
	static void BeginColumns(char const* label_, int numColumns_,bool border_ = true);
	//次の列へ移る
	static void NextColumn();
	//列の分割を終える
	static void EndColumns();


	//ボタン
	static bool Button(char const* label_);
	//チェックボックス（そのまま）
	static void Checkbox(char const* label_, bool& value_);
	
	
	//スライダー
	template<typename ValueType>
	static bool Slider(char const* label_, ValueType& value_, ValueType min_, ValueType max_);
	//ベクタ3専用
	static void DragVector3(char const* label_, Vector3& vec3_, float speed_ = 0.01f);
	//4x4行列の出力
	static void OutputMatrix4x4(char const* label_, Matrix4x4 const& matrix4x4_);
	//カラー(Vector4<float>)
	static void ColorEdit4(char const* label_, Vector4<float>& vec4_);
	//カラーVector3
	static void ColorEdit3(char const* label_, Vector3& vec3_);

	//ラジオボタン
	static bool RadioButtonBool(char const* label_, int value_, int dst_);	
	
	//折り畳み
	static bool TreeNodeBool(char const* label_);
	static void TreePop();
	
	
	//子ウィンドウ開始
	static void BeginChild(char const* label_, float width_ = 0.0f, float height_ = 0.0f);
	static void EndChild();
	//子ウィンドウのスクロールが下端にいるか
	static bool IsScrollAtBottom();
	//子ウィンドウを下端までスクロールさせる
	static void ScrollToBottom();
	
	//メニュー
	static bool BeginMenuBool(char const* label_);
	static void EndMenu();
	static bool MenuItemBool(char const* label_);
	

	//テクスチャ描画
	static void Image(D3D12_GPU_DESCRIPTOR_HANDLE gpuHandle_, float sizeX_, float sizeY_);
	static bool ImageButton(char const* label_, D3D12_GPU_DESCRIPTOR_HANDLE gpuHandle_, float sizeX_, float sizeY_);


	//セレクト可能
	static bool SelectableBool(char const* label_, bool selected_ = false);

	//タブバー
	static bool BeginTabBarBool(char const* label_);
	static void EndTabBar();
	//タブ項目。必ずタブバーの中で呼ぶ
	static bool BeginTabItemBool(char const* label_);
	static void EndTabItem();


	//文字列入力
	static void InputText(char const* label_, std::string& dst_);


	//折れ線グラフを描画する
	static void PlotLines
	(
		char const* label_,
		float const* values_,
		int numValues_,
		int offset_ = 0,
		char const* overlayText_ = nullptr,
		float scaleMin_ = FLT_MAX,
		float scaleMax_ = FLT_MAX,
		float width_ = 0.0f,
		float height_ = 0.0f
	);

	//ウィンドウを常にフォーカスさせる
	static void AlwaysFocus();


	template<FavoriteColor colorType>
	static auto const& Color() { return ColorTable<colorType>::kCol; }

	static void AddTriangleFilled
	(
		Vector2 const& p1_,
		Vector2 const& p2_,
		Vector2 const& p3_,
		Vector4<UINT> const& color_
	);

	static void AddRectFilled
	(
		Vector2 const& min_,
		Vector2 const& max_,
		Vector4<UINT> const& color_
	);

	static Vector2 GetContentRegionAvail();

	static bool InvisibleButton
	(
		char const* label_,
		Vector2 const& size_
	);

	static void AddText
	(
		Vector2 const& pos_,
		char const* text_,
		Vector4<UINT> const& color_
	);

	static Vector2 GetCursorScreenPos();

	static bool IsItemDeactivatedAfterEdit();
	static bool IsItemActive();

private:

	//おれのお気に入りのカラーテーブル
	template<FavoriteColor colorType>
	struct ColorTable;

	//アタッチフラグをImGui用に変換
	static int ConvertAttachFlagsToImGuiStyle(WindowAttach flags_);

	//以下デバッグ用
	static inline std::string curWindowName;
	static inline int treeNodeCnt{};
	static inline int childCnt{};
	static inline int menuCnt{};
	static inline int tabBarCnt{};
	static inline int tabItemCnt{};
	static inline int columnsCnt{};

	static void Debug();

};

template<>
bool ImGuiInterface::Slider(char const* label_, int& value_, int min_, int max_);

template<>
bool ImGuiInterface::Slider(char const* label_, float& value_, float min_, float max_);

template<>
struct ImGuiInterface::ColorTable<ImGuiInterface::FavoriteColor::kRed>
{
	static constexpr Vector4<float> kCol = { 1.0f, 0.25f, 0.15f, 1.0f };
};
template<>
struct ImGuiInterface::ColorTable<ImGuiInterface::FavoriteColor::kWhite>
{
	static constexpr Vector4<float> kCol = { 0.75f, 0.75f, 0.75f, 1.0f };
};
template<>
struct ImGuiInterface::ColorTable<ImGuiInterface::FavoriteColor::kGreen>
{
	static constexpr Vector4<float> kCol = { 0.15f, 1.0f, 0.45f, 1.0f };
};
template<>
struct ImGuiInterface::ColorTable<ImGuiInterface::FavoriteColor::kYellow>
{
	static constexpr Vector4<float> kCol = { 0.75f, 0.75f, 0.2f, 1.0f };
};
template<>
struct ImGuiInterface::ColorTable<ImGuiInterface::FavoriteColor::kGray>
{
	static constexpr Vector4<float> kCol = { 0.35f, 0.35f, 0.35f, 1.0f };
};


