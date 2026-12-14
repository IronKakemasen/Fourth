#pragma once

class Nexus;

class AudioContext
{
	//読み込んだサウンドファイルのライブラリ
	class SoundLibrary;
	//ローダーとSoundLibraryを使って、Registryに存在する全てのサウンドファイルを読み込む
	class SoundDataCreator;
	//音の再生、ストップなど操作全般
	class Audio;


public:

	struct NexusFieldProof;

	AudioContext(NexusFieldProof proof_);
	~AudioContext();



private:

	std::unique_ptr<SoundLibrary> soundLibrary;
	std::unique_ptr<Audio> audio;

};

struct AudioContext::NexusFieldProof
{
private:
	friend class Nexus;
	explicit NexusFieldProof() = default;

};


