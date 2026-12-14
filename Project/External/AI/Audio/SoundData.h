#pragma once
#include <mmsystem.h>
#include <mmreg.h>


//12/14 AIに作成してもらったサウンドファイルのローダー
//デコード済みのサウンドデータ
//XAudio2のソースボイス作成(WatchFormat)と、バッファ提出(pcm)にそのまま使える形
struct SoundDataAI
{
	WAVEFORMATEX const* WatchFormat()const
	{
		return reinterpret_cast<WAVEFORMATEX const*>(formatBytes.data());
	}

	//読み込みに失敗した場合は空
	bool IsEmpty()const
	{
		return formatBytes.empty() || pcm.empty();
	}

	//再生時間(秒)
	float GetDurationSeconds()const
	{
		if (IsEmpty() || WatchFormat()->nAvgBytesPerSec == 0) return 0.0f;
		return static_cast<float>(pcm.size()) / static_cast<float>(WatchFormat()->nAvgBytesPerSec);
	}

	//WAVEFORMATEX(チャンネル数などによってはWAVEFORMATEXTENSIBLE)のバイト列
	std::vector<BYTE> formatBytes;
	//デコード済みのPCMデータ
	std::vector<BYTE> pcm;
};
