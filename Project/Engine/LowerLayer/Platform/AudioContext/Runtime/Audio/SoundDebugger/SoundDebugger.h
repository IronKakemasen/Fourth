#pragma once
#include "../Audio.h"
#include "../../../SoundType.h"


class AudioContext::Audio::SoundDebugger
{
	class WorkspaceWindow
	{
	public:

		//ワークスペースウィンドウにツールを展開する
		void ExpandToolsInWindow();

	private:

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

	void Update();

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

