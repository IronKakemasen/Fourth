#include "PreCompileHeader.h"
#include "FrameRateScaler.h"
#include "../../FrameController/FrameController.h"


//外部
#include "ImGuiInterface.h"

#include "Counter/Counter.h"

namespace
{
	auto const fileName = "FrameRateScaler.cpp";
}

FrameContext::FrontlineSystems::FrameRateScaler::FrameRateScaler(NexusFieldProof proof_) 
{
	timedScalingCounter = std::make_unique<Counter>(Counter::Type::kSubstract,false);
}

FrameContext::FrontlineSystems::FrameRateScaler::~FrameRateScaler()
{

}


void FrameContext::FrontlineSystems::FrameRateScaler::Update(FrameController& frameController_)
{
	float realDeltaTime = frameController_.WatchDeltaTime();
	
	if (status == Status::kPause)
	{
		//コマ送りの要求があれば、1フレームだけ進める
		scaledDeltaTime = stepRequested ? kStepDeltaTime : 0.0f;
		stepRequested = false;

		return;
	}

	//ポーズ中でなければコマ送りの要求は無効にしておく
	stepRequested = false;

	//スケーリングの時間をデルタタイムで減らしていく
	timedScalingCounter->Count(realDeltaTime);

	scaledDeltaTime = realDeltaTime * WatchTimeScale();
}

void FrameContext::FrontlineSystems::FrameRateScaler::SetTimeScale(float scale_)
{
	ErrorMessageOutput::Assert::DetectError
	(
		scale_ >= 0.0f,
		"タイムスケールに負の値は設定できない",
		fileName
	);

	timeScale = scale_;
}

void FrameContext::FrontlineSystems::FrameRateScaler::SetTimeScaleForDuration(float scale_, float seconds_)
{
	ErrorMessageOutput::Assert::DetectError
	(
		scale_ >= 0.0f,
		"タイムスケールに負の値は設定できない",
		fileName
	);

	ErrorMessageOutput::Assert::DetectError
	(
		seconds_ > 0.0f,
		"seconds_は0より大きくする必要がある",
		fileName
	);

	timedScalingCounter->SetTime(seconds_);
	timedScalingCounter->Restart();
	timedScale = scale_;
}

template< >
void FrameContext::FrontlineSystems::FrameRateScaler::ToggleStatus
<FrameContext::FrontlineSystems::Status::kResume>()
{
	status = Status::kResume;
	stepRequested = false;
}

template< >
void FrameContext::FrontlineSystems::FrameRateScaler::ToggleStatus
<FrameContext::FrontlineSystems::Status::kPause>()
{
	status = Status::kPause;
}

void FrameContext::FrontlineSystems::FrameRateScaler::Step()
{
	stepRequested = true;

}

float FrameContext::FrontlineSystems::FrameRateScaler::WatchScaledDeltaTime()const
{
	return scaledDeltaTime;
}

float FrameContext::FrontlineSystems::FrameRateScaler::WatchTimeScale()const
{
	return !timedScalingCounter->IsEnd() ? timedScale : timeScale;
}

bool FrameContext::FrontlineSystems::FrameRateScaler::IsPaused()const
{
	return status == Status::kPause;
}

void FrameContext::FrontlineSystems::FrameRateScaler::Debug()
{
	ImGuiInterface::Slider("##timeScale", timeScale, 0.0f, 1.0f);
}

void FrameContext::FrontlineSystems::FrameRateScaler::Reset()
{
	timeScale = 1.0f;
	timedScalingCounter->Finish();
	stepRequested = false;

#ifndef NDEBUG

	status = Status::kPause;

#endif // !NDEBUG

	Logger::ConsoleLog<Logger::kSystemLike>("Reset FrameRateScaler");
}

