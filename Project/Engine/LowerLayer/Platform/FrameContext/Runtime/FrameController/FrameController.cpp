#include "PreCompileHeader.h"
#include "FrameController.h"

#include <timeapi.h>

namespace
{
	auto const fileName = "FrameController.cpp";
}

FrameContext::FrameController::FrameController(NexusFieldProof proof_)
{
	LARGE_INTEGER freq;
	ErrorMessageOutput::Abort::DetectError
	(
		QueryPerformanceFrequency(&freq) != 0,
		"QueryPerformanceFrequency()でエラー",
		fileName
	);

	frequency = freq.QuadPart;
	
	//Sleepの精度を上げる
	timeBeginPeriod(kTimerResolutionMs);
	
	//1フレームに使える時間
	SetTargetFPS(kDefaultTargetFPS);
	
	lastFrameCounter = QueryCounter();
}
FrameContext::FrameController::~FrameController()
{
	timeEndPeriod(kTimerResolutionMs);
}
void FrameContext::FrameController::ControlFrameRate(NexusFieldProof proof_, AgentKey key_)
{
	if (frameTicks > 0)
	{
		int64_t const target = lastFrameCounter + frameTicks;
		
		//目標時刻までの残り時間
		double const remainMs = double(target - QueryCounter()) * 1000.0 / double(frequency);
		
		//残りが長ければ最後の数msを残してSleepで待つ
		if (remainMs > kSpinMarginMs)
		{
			Sleep(DWORD(remainMs - kSpinMarginMs));
		}

		//残りは空回しで待つ
		while (QueryCounter() < target)
		{
			YieldProcessor();
		}
	}

	int64_t now = QueryCounter();
	rawDeltaTime = float(double(now - lastFrameCounter) / double(frequency));
	deltaTime = rawDeltaTime < kMaxDeltaTime ? rawDeltaTime : kMaxDeltaTime;
	lastFrameCounter = now;

}
void FrameContext::FrameController::SetTargetFPS(UINT fps_)
{
	targetFPS = fps_;
	frameTicks = fps_ == 0 ? 0 : frequency / fps_;
}

UINT FrameContext::FrameController::WatchTargetFPS()const
{
	return targetFPS;
}

float FrameContext::FrameController::WatchDeltaTime()const
{
	return deltaTime;
}

float FrameContext::FrameController::WatchRawDeltaTime()const
{
	return rawDeltaTime;
}

int64_t FrameContext::FrameController::QueryCounter()
{
	LARGE_INTEGER counter;
	QueryPerformanceCounter(&counter);
	return counter.QuadPart;
}
