#pragma once
#include "../Audio.h"
#include "../../../SoundType.h"

#include "../../../../../../Math/Vector/Vector2.h"
#include "../../../../../../Math/Vector/Vector4.h"


class AudioContext::Audio::SoundDebugger
{
	using Sounds = std::array<std::map<std::string, std::unique_ptr<Playbacker>>, (UINT)SoundType::Tag::kCount>;
	
	class WorkspaceWindow
	{
	public:

		//ワークスペースウィンドウにツールを展開する
		SoundType::Tag ExpandToolsInWindow
		(
			Sounds& sounds_,
			DebugContextDiplomat& debugContextDiplomat_
		);

	private:

		//選択しているサウンドファイル名とタグ
		std::optional<std::pair<SoundType::Tag, std::string>> focusedSound;

		//サウンドファイルの一覧を表示する(選択できる)
		void ShowSelectableFiles
		(
			Sounds const& sounds_,
			DebugContextDiplomat& debugContextDiplomat_
		);

		//ワークスペースウィンドウクラスに、こちら側でフォーカスしているサウンド名を知らせる
		void NotifyFocusedName
		(
			DebugContextDiplomat& debugContextDiplomat_,
			std::string const& name_
		);

		//タイルを描画する
		void RenderTile(Vector2 const& itemLT_, bool isSelected_)const;

		//音符？をなんとか描画する
		void RenderMusicNote(Vector2 const& itemLT_, SoundType::Tag tag_)const;

		//ファイルの当たり判定の縦横
		static inline const Vector2 kTileRect = { 105.0f ,100.0f };

		//音符？の色
		static constexpr std::array<Vector4<UINT>, UINT(SoundType::Tag::kCount)> kMusicNoteColors =
		{
			Vector4<UINT>{50, 150, 80, 255},
			Vector4<UINT>{50, 80, 150, 255}
		};

		//タイルの色。0が選択されていないとき、1がされるとき
		static constexpr std::array<Vector4<UINT>, UINT(SoundType::Tag::kCount)> kTileColor
		{
			Vector4<UINT>{ 40, 40, 60, 40 },
			Vector4<UINT>{ 120, 120, 70, 40 }
		};

		//音符アイコンの左上頂点から中央位置へのオフセット
		static inline const Vector2 kIconCenterOffset{ 48.0f,52.0f };

		//アイテムの左上座標を調整するためのオフセット
		static inline const Vector2 kItemLTAdjustment{ 2.5f,7.5f };

		//サウンド名のオフセット
		static inline const Vector2 kSoundNameOffset{ 17.0f, 78.0f };

	};

	class InspectorWindow
	{
	public:

		//インスペクターウィンドウでフォーカスされているサウンド名をもらい、
		//それのデバッグ表示を行う
		void ShowSooundInfoInInWindow
		(
			Sounds& sounds_,
			SoundType::Tag selectedTag_,
			DebugContextDiplomat& debugContextDiplomat_
		);

	private:

		//フォーカスされた名前のサウンドを検索
		void FindFocusedSound
		(
			Sounds& sounds_,
			std::string const& dstName_,
			SoundType::Tag selectedTag_
		);

		std::string focusedSoundName{};
		Playbacker* playbacker = nullptr;
		
	};

public:

	SoundDebugger
	(
		NexusFieldProof prood_,
		Core& core_, 
		SoundLibrary& soundLibrary_
	);

	~SoundDebugger();

	void Update(DebugContextDiplomat& debugContextDiplomat_);

private:

	//全サウンドの視聴ができるようにするので、全てのサウンドデータをもとにPlaybackerを作成する
	void CreateAllSoundPlaybackers
	(
		Core& core_,
		SoundLibrary& soundLibrary_
	);

	WorkspaceWindow workspaceWindow;
	InspectorWindow inspectorWindow;

	Sounds sounds;
};

