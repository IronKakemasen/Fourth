#pragma once
#include "../../FrameContext.h"


class FrameContext::FrameController
{

public:
	FrameController(NexusFieldProof proof_);
	~FrameController();

	//1フレームに1回呼ぶ
	//FPS上限に達するまで待ち、デルタタイムを更新する
	void ControlFrameRate(NexusFieldProof proof_,AgentKey key_);
	
	//fps上限を設定する(0で上限なし)
	void SetTargetFPS(UINT fps_);
	UINT WatchTargetFPS()const;
	
	//上限でクランプ済みデルタタイム
	float WatchDeltaTime()const;
	//クランプしていないバージョン
	float WatchRawDeltaTime()const;

private:
	
	int64_t QueryCounter();

	//QueryPerformanceCounterの周波数
	int64_t frequency{};
	//前フレームの先頭のカウンタ値
	int64_t lastFrameCounter{};
	//1フレームのカウンタ数
	int64_t frameTicks{};
	UINT targetFPS = kDefaultTargetFPS;

	float deltaTime{};
	float rawDeltaTime{};

	//OSのタイマーが時間を進める最小の刻み幅
	static constexpr UINT kTimerResolutionMs = 1;
	//Sleepの誤差を吸収するために待機の最後を空回しで待つ時間
	static constexpr double kSpinMarginMs = 2.0;
	//デルタタイムの上限。ブレークポイントとかで停止した後の飛びを防ぐため
	static constexpr float kMaxDeltaTime = 0.1f;
	//リフレッシュレートを上限にするなら0
	static constexpr UINT kDefaultTargetFPS = 0;

};
