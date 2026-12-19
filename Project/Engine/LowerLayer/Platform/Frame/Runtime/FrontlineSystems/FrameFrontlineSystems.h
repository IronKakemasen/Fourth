#pragma once
#include "../../FrameContext.h"

class DebugContextDiplomat;

class FrameContext::FrontlineSystems
{
	//ワークスペースウィンドウでパフォーマンスの表示、スタート、コマ送りなど
	class FrameDebugger;
	//フレームレートをスケーリングしてヒットストップやスローの演出をする
	class FrameRateScaler;

public:

	enum class Status
	{
		kResume,
		kPause
	};

	FrontlineSystems
	(
		NexusFieldProof proof_,
		FrameController& frameController_
	);

	~FrontlineSystems();

	void Update(DebugContextDiplomat& debugContextDiplomat_);
	void Reset();

	template<Status status>
	void ToggleStatus();
	void SetTimeScale(float scale_);
	void SetTimeScaleForDuration(float scale_, float seconds_);
	void Step();
	float WatchTimeScale()const;
	bool IsPaused()const;

	//スケーリングされたデルタタイムを返す。基本はこっち
	float WatchScaledDeltaTime()const;
	//スケーリングされていないデルタタイムを返す。スローやストップの影響を受けたくなければこれを
	float WatchDeltaTime()const;


private:

	std::unique_ptr<FrameDebugger> frameDebugger;
	std::unique_ptr<FrameRateScaler> frameRateScaler;

	FrameController& frameController;

};

