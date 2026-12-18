#pragma once

class Nexus;
class AudioContextDiplomat;

class AudioContext
{
	//読み込んだサウンドファイルのライブラリ
	class SoundLibrary;
	//ローダーとSoundLibraryを使って、Registryに存在する全てのサウンドファイルを読み込む
	class SoundDataCreator;
	//音の再生、ストップなど操作全般
	class Audio;
	//FrontlineSystemsをシーンへ割り当てる
	class FSDispatcher;

public:

	//シーンが1つ所持する前線システム
	class FrontlineSystems;

	class ExecutionAgent;

	struct NexusFieldProof;
	struct AgentKey;

	AudioContext(NexusFieldProof proof_);
	~AudioContext();

	auto& RefDiplomat() { return *diplomat; }

private:

	std::unique_ptr<SoundLibrary> soundLibrary;
	std::unique_ptr<Audio> audio;
	std::unique_ptr<FSDispatcher> fsDispatcher;
	std::unique_ptr<AudioContextDiplomat> diplomat;
};

struct AudioContext::NexusFieldProof
{
private:
	friend class Nexus;
	explicit NexusFieldProof() = default;

};

struct AudioContext::AgentKey
{
private:
	friend class ExecutionAgent;
	explicit AgentKey() = default;

};

