#include "PreCompileHeader.h"
#include "FrameFrontlineSystems.h"
#include "FrameDebugger/FrameDebugger.h"
#include "FrameRateScaler/FrameRateScaler.h"
#include "../FrameController/FrameController.h"


FrameContext::FrontlineSystems::FrontlineSystems
(
	NexusFieldProof proof_,
	FrameController& frameController_
):frameController(frameController_)
{
	frameRateScaler = std::make_unique<FrameRateScaler>(proof_);
	Logger::Log("Instantiate: FrameRateScaler", "FrameFrontlineSystems");

	frameDebugger = std::make_unique<FrameDebugger>(proof_);
	Logger::Log("Instantiate: FrameDebugger", "FrameFrontlineSystems");
	
}


FrameContext::FrontlineSystems::~FrontlineSystems()
{

}

void FrameContext::FrontlineSystems::Update(DebugContextDiplomat& debugContextDiplomat_)
{
	//フレームレートのスケーリングなど
	frameRateScaler->Update(frameController);

	//パフォーマンスの表示など
	frameDebugger->Update(*frameRateScaler, frameController, debugContextDiplomat_);
}

void FrameContext::FrontlineSystems::Reset()
{
	frameRateScaler->Reset();
	Logger::ConsoleLog<Logger::kInfo>("Reset FrameRateScaler");
}


void FrameContext::FrontlineSystems::SetTimeScale(float scale_)
{
	frameRateScaler->SetTimeScale(scale_);
}

void FrameContext::FrontlineSystems::SetTimeScaleForDuration(float scale_, float seconds_)
{
	frameRateScaler->SetTimeScaleForDuration(scale_, seconds_);
}

void FrameContext::FrontlineSystems::Step()
{
	frameRateScaler->Step();
}

float FrameContext::FrontlineSystems::WatchScaledDeltaTime()const
{
	return frameRateScaler->WatchScaledDeltaTime();
}

float FrameContext::FrontlineSystems::WatchDeltaTime()const
{
	return frameController.WatchDeltaTime();
}

float FrameContext::FrontlineSystems::WatchTimeScale()const
{
	return frameRateScaler->WatchTimeScale();
}

bool FrameContext::FrontlineSystems::IsPaused()const
{
	return frameRateScaler->IsPaused();
}

template<FrameContext::FrontlineSystems::Status status>
void FrameContext::FrontlineSystems::ToggleStatus()
{
	frameRateScaler->ToggleStatus<status>();
}



template
void FrameContext::FrontlineSystems::ToggleStatus<FrameContext::FrontlineSystems::Status::kPause>();
template
void FrameContext::FrontlineSystems::ToggleStatus<FrameContext::FrontlineSystems::Status::kResume>();
