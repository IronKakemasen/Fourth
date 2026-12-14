#pragma once
#include "SoundData.h"

//12/14 AIに作成してもらったサウンドファイルのローダー

//wav, mp3 をPCMにデコードして読み込む(MediaFoundation使用)
class SoundFileLoaderAI
{

public:

	//失敗した場合は空のSoundDataAIを返す
	static SoundDataAI Load(std::string const& filePath_);
	
private:

	//念のためのファイル指定子チェック
	static void CheckExtension(std::string const& filePath_);

};