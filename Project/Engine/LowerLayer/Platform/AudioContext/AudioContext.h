#pragma once

class Nexus;

class AudioContext
{
	//読み込んだサウンドファイルのライブラリ
	class SoundLibrary;
	//ローダーとSoundLibraryを使って、Registryに存在する全てのサウンドファイルを読み込む
	class SoundDataCreator;

public:

	struct NexusFieldProof;

	AudioContext(NexusFieldProof proof_);
	~AudioContext();



private:

	std::unique_ptr<SoundLibrary> soundLibrary;

};

struct AudioContext::NexusFieldProof
{
private:
	friend class Nexus;
	explicit NexusFieldProof() = default;

};


