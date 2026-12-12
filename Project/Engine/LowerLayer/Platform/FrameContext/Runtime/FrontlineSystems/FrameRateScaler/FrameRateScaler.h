#pragma once
#include "../FrontlineSystems.h"

class Counter;

//シーンごとに1つ持つ
//実デルタタイムにタイムスケールを掛けて、そのシーンで使う時間を作る
class FrameContext::FrontlineSystems::FrameRateScaler
{
public:

	enum class Status
	{
		kResume,
		kPause
	};


	FrameRateScaler
	(
		NexusFieldProof proof_,
		FrameController& frameController_
	);

	~FrameRateScaler();

	void Update(NexusFieldProof proof_, AgentKey key_);
	
	//タイムスケール(1.0で通常、0.5で半分の速さ)を設定する。0以上で
	void SetTimeScale(float scale_);
	
	//一定時間だけタイムスケールを切り替える
	void SetTimeScaleForDuration(float scale_, float seconds_);
	
	//ポーズする。ポーズ中のスケール済みデルタは0
	template<Status status>
	void ToggleStatus();

	//ポーズ中に1フレームだけ進める(コマ送り)
	void Step();
	
	//スケール済みデルタタイム
	float WatchScaledDeltaTime()const;
	
	//タイムスケール
	float WatchTimeScale()const;
	
	//停止中かどうか
	bool IsPaused()const;

private:

	//コマ送りのときに進める1フレームの時間(秒)
	static constexpr float kStepDeltaTime = 1.0f / 60.0f;

	//通常時のタイムスケール
	float timeScale = 1.0f;
	Status status = Status::kPause;
	
	//コマ送りするかどうか
	bool stepRequested = false;
	
	//スケールかかったデルタタイム
	float scaledDeltaTime{};

	//時限付きタイムスケールと残り時間
	float timedScale{};
	std::unique_ptr<Counter> timedScalingCounter;

	FrameController& frameController;


};

template<>
void FrameContext::FrontlineSystems::FrameRateScaler::ToggleStatus
<FrameContext::FrontlineSystems::FrameRateScaler::Status::kPause>();

template<>
void FrameContext::FrontlineSystems::FrameRateScaler::ToggleStatus
<FrameContext::FrontlineSystems::FrameRateScaler::Status::kResume>();
