#include "SoundDebugger.h"
#include "../Playbacker/AudioPlaybacker.h"


//外部
#include "../../../../../DebugSystem/Runtime/ImGuiDebugger/InspectorWindow/InspectorWindow.h"
#include "../../../../../DebugSystem/DebugContextDiplomats.h"

void AudioContext::Audio::SoundDebugger::InspectorWindow::ShowSooundInfoInInWindow
(
	Sounds& sounds_,
	SoundType::Tag selectedTag_,
	DebugContextDiplomat& debugContextDiplomat_
)
{
	//デバッグエージェントから現在、ヒエラルキーウィンドウでフォーカスしている名前を教えてもらう
	auto& debugAgent = debugContextDiplomat_.Access<DebugContext::ExecutionAgent>();
	auto const& currentFocusedName = debugAgent.WatchCurrentFocusedName<SoundDataAI>
		(DebugContext::ExecutionAgent::InspectorWindowWriterLicence{});

	//名前入ってなかったらリターン
	if (currentFocusedName.size() == 0 || selectedTag_ == SoundType::Tag::kCount)
	{
		focusedSoundName.clear();
		playbacker = nullptr;
		return;
	}

	//サウンド検索
	FindFocusedSound(sounds_, currentFocusedName, selectedTag_);

	//検索したサウンドクラスが無くてもリターン
	if (!playbacker) return;

	ImGuiInterface::Window inspectorWindow
	(
		DebugContext::ImGuiDebugger::InspectorWindow::kWindowName,
		DebugContext::ImGuiDebugger::InspectorWindow::kWindowAttach
	);

	std::string soundTypeString = "Type: " + SoundType::SoundTagName(selectedTag_);
	ImGuiInterface::TextColored(ImGuiInterface::Color<ImGuiInterface::kGreen>(), soundTypeString.c_str());

	//検索したplaybackerをデバッグ出力する
	playbacker->Debug();

}

void AudioContext::Audio::SoundDebugger::InspectorWindow::FindFocusedSound
(
	Sounds& sounds_,
	std::string const& dstName_,
	SoundType::Tag selectedTag_
)
{
	//サウンド名のキャッシュが空だったり、別のサウンド名が引数に来た時に検索する
	if (focusedSoundName.size() == 0 || focusedSoundName != dstName_)
	{
		focusedSoundName = dstName_;
		
		auto& dstMap = sounds_[UINT(selectedTag_)];
		auto it = sounds_[UINT(selectedTag_)].find(dstName_);
		
		if (it == dstMap.end())
		{
			playbacker = nullptr;
			return;
		}

		playbacker = (*it).second.get();
	}
}
