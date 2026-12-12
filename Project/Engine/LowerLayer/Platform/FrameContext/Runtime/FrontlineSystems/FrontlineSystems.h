#pragma once
#include "../../FrameContext.h"



class FrameContext::FrontlineSystems
{
	//ワークスペースウィンドウでパフォーマンスの表示、スタート、コマ送りなど
	class FrameDebugger;
	//フレームレートをスケーリングしてヒットストップやスローの演出をする
	class FrameRateScaler;

public:

	FrontlineSystems
	(
		NexusFieldProof proof_,
		FrameController& frameController_
	);

	~FrontlineSystems();

private:

	std::unique_ptr<FrameDebugger> frameDebugger;
	std::unique_ptr<FrameRateScaler> frameRateScaler;

	FrameController& frameController;

};

