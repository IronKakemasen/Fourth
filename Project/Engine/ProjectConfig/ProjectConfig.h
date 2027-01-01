#pragma once

//バッファのユニークID
using BufferUniqueID = uint32_t;
//srv/uavディスクリプタヒープ上のインデックス
using SRVHeapIndex = uint32_t;
//メッシュデータのID
using MeshDataID = uint32_t;
//ソースボイスに対するハンドル
using PlaybackId = std::uint64_t;

static constexpr UINT kInvalid = 0xffffffff;


///+///////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///+///////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///+///////////////////////////////////////////////////////////////////////////////////////////////////////////////////
namespace ProjectConfig
{
	struct Window
	{
		Window();

		static void LoadData()
		{
			static Window window;
		}

		static inline constexpr LPCWSTR kTitle = L"Fourth";
		static constexpr std::array<float, 4> kColor = { 0.0f,0.0f,0.0f,1.0f };
		static constexpr float kDefaultFovY = MathConstants::kPi * MathConstants::kHalf;

		static auto const& FirstSceneDebug() { return kFirstSceneDebug; }
		static auto const& FirstSceneRelease() { return kFirstSceneRelease; }
		static auto const Width() { return kWidth; }
		static auto const Height() { return kHeight; }

	private:

		static inline std::string kFirstSceneRelease = "";
		static inline std::string kFirstSceneDebug = "";
		static inline UINT kWidth{};
		static inline UINT kHeight{};

	};

	namespace Render
	{
		enum class NumBuffer
		{
			kSingleBuffer = 1,
			kDoubleBuffer = 2
		};

		enum class BufferSize
		{
			//モデル用のTransformMatrixConatinerバッファの
			kTransformMatrixContainer = 200,
			//描画対象別のマテリアルインデックス群配列バッファ
			kMaterialIndexGroupArr = 200,
			//直接光のバッファ
			kDirectionalLight = 1,
			//ポイントライトのバッファ
			kPointLight = 15,
			kSpotLight = 5 ,
			kRectLight = 10

		};

		constexpr D3D_SHADER_MODEL kRequiredShaderModel = D3D_SHADER_MODEL_6_6;
		constexpr DXGI_FORMAT kSwapChainBufferFormat	= DXGI_FORMAT_R16G16B16A16_FLOAT;
	}

	namespace Debug
	{

#ifdef _DEBUG

		////DebugLayer
		constexpr bool kEnableDebugLayer		= true;
		//ポインター破壊検知
		constexpr bool kEnablePointerValidator	= true;
		//Comptrのリークチェック
		constexpr bool kEnableLeakChecker		= true;
		//Jsonファイルを読み込むときに型チェックを行うかどうか
		constexpr bool kEnableJsonDataCheck		= true;

#elif DEVELOP

		constexpr bool kEnableDebugLayer = false;
		constexpr bool kEnablePointerValidator = false;
		constexpr bool kEnableLeakChecker = false;
		constexpr bool kEnableJsonDataCheck = false;

#endif // DEBUG


#ifndef NDEBUG

		//ImGuiのメソッド呼び出しの整合チェック
		constexpr bool kEnableImGuiCallCheck = false;

		struct ImGuiLayout
		{
		private:
			static float constexpr kLittleSpaceX = 0.0025f;
			static float constexpr kLittleSpaceY = 0.005f;

		public:

			//シーンビューのサイズ
			static float constexpr kSceneViewImageRateX	 = 0.575f;
			static float constexpr kSceneViewImageRateY	 = kSceneViewImageRateX;

			//アナザービューのサイズ
			static float constexpr kAnotherViewImageRateX = kSceneViewImageRateX * 0.5f;
			static float constexpr kAnotherViewImageRateY = kSceneViewImageRateY * 0.5f;


			//シーンビューウィンドウのサイズ
			static float constexpr kSceneViewWindowRateX = kSceneViewImageRateX + 0.0125f;
			static float constexpr kSceneViewWindowRateY = kSceneViewImageRateY + 0.071f;

			//ヒエラルキーウィンドウのサイズ
			static float constexpr kHierarchyWindowRateX = 0.135f;
			static float constexpr kHierarchyWindowRateY = 1.0f - kLittleSpaceY * 2.0f;

			//インスペクターウィンドウのサイズ
			static float constexpr kInspectorWindowRateX = (1.0f - (kSceneViewWindowRateX + kHierarchyWindowRateX + kLittleSpaceX * 3.0f)) - kLittleSpaceX;
			static float constexpr kInspectorWindowRateY = 1.0f - kLittleSpaceY * 2.0f;

			//ワークスペースウィンドウのサイズ
			static float constexpr kWorkspaceWindowRateX = (1.0f - (kHierarchyWindowRateX + kInspectorWindowRateX + kLittleSpaceX * 3.0f)) - kLittleSpaceX ;
			static float constexpr kWorkspaceWindowRateY = (1.0f - (kSceneViewWindowRateY + kLittleSpaceY * 3.0f));

			//追加で表示するビューウィンドウのサイズ
			static float constexpr kAnotherViewWindowRateX = kSceneViewWindowRateX * 0.525f;
			static float constexpr kAnotherViewWindowRateY = kSceneViewWindowRateY * 0.565f;


			//ヒエラルキーウィンドウのポジション
			static float constexpr kHierarchyWindowPosX	= kLittleSpaceX;
			static float constexpr kHierarchyWindowPosY	= kLittleSpaceY;

			//シーンビューウィンドウのポジション
			static float constexpr kSceneViewWindowPosX	= kHierarchyWindowPosX + kHierarchyWindowRateX + kLittleSpaceX;
			static float constexpr kSceneViewWindowPosY	= kLittleSpaceY;

			//インスペクターウィンドウのポジション
			static float constexpr kInspectorWindowPosX	= kSceneViewWindowPosX + kSceneViewWindowRateX + kLittleSpaceX;
			static float constexpr kInspectorWindowPosY	= kLittleSpaceY;

			//ワークスペースウィンドウのポジション
			static float constexpr kWorkspaceWindowPosX	= kHierarchyWindowRateX + kLittleSpaceX * 2.0f;
			static float constexpr kWorkspaceWindowPosY	= kSceneViewWindowPosY + kSceneViewWindowRateY + kLittleSpaceY;

		};

#endif

	}

	namespace Core
	{
		constexpr uint32_t kNumDescriptorsRTVHeap = 16;
		constexpr uint32_t kNumDescriptorSRVHeap  = 1024;
		constexpr uint32_t kNumDescriptorsDSVHeap = 16;
	}

	namespace Texture
	{
		//ノーデータテクスチャのファイル名
		static inline std::string const kNoDataAlbedoTex	= "noData_albedo";
		static inline std::string const kNoDataNormalTex	= "noData_normal";
		static inline std::string const kNoDataEmissiveTex  = "noData_emissive";
		static inline std::string const kNoDataSprite		= "noData_albedo";

	}
}
///+///////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///+///////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///+///////////////////////////////////////////////////////////////////////////////////////////////////////////////////
