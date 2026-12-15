#pragma once
#include "../Audio.h"
#include "../../../SoundType.h"


class AudioContext::Audio::SoundDebugger
{
	class WorkspaceWindow
	{
	public:

		//ワークスペースウィンドウにツールを展開する
		void ExpandToolsInWindow(DebugContextDiplomat& debugContextDiplomat_);

	private:

		//サウンドファイルの一覧を表示する(選択できる)
		void ShowSelectableFiles(DebugContextDiplomat& debugContextDiplomat_);

		//ワークスペースウィンドウクラスに、こちら側でフォーカスしているサウンド名を知らせる
		void NotifyFocusedName
		(
			DebugContextDiplomat& debugContextDiplomat_,
			std::string const& name_
		);
	};

	class HierarchyWindow
	{
	public:


	private:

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
	HierarchyWindow hierarchyWindow;

	std::array<std::map<std::string, std::unique_ptr<Playbacker>>, (UINT)SoundType::kCount> sounds;
};

