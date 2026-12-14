#pragma once
#include "SoundData.h"

//12/14 AIに作成してもらったサウンドファイルのローダー

//wav, mp3 をPCMにデコードして読み込む(MediaFoundation使用)
class SoundLoaderAI
{

public:

	//MFStartup/MFShutdownを対で呼ぶ(MF側で参照カウントされている)
	//まとめて読み込むときは、呼び出し側が先に1つ作って生かしておく
	//→Loadのたびにメディアファンデーションが立ち上がって落ちるのを防げる
	//(作らずにLoadだけ呼んでも動く。その場合はLoadごとに立ち上がる)
	class MediaFoundationSession
	{
	public:
		MediaFoundationSession();
		~MediaFoundationSession();
		MediaFoundationSession(MediaFoundationSession const&) = delete;
		MediaFoundationSession& operator=(MediaFoundationSession const&) = delete;
		bool IsStarted()const { return started; }
	private:
		bool started = false;
	};

	//失敗した場合は空のSoundDataAIを返す
	static SoundDataAI Load(std::string const& filePath_);

private:

	//念のためのファイル指定子チェック
	static void CheckExtension(std::string const& filePath_);

};