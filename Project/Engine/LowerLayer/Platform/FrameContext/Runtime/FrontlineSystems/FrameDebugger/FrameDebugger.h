#pragma once
#include "../FrameFrontlineSystems.h"


class FrameContext::FrontlineSystems::FrameDebugger
{
public:

	FrameDebugger(NexusFieldProof proof_);
	
	void Update
	(
		FrameRateScaler& frameRateScaler_,
		FrameController& frameController_,
		DebugContextDiplomat& debugContextDiplomat_
	);

private:

	class WorkspaceWindow
	{
	public:

		//ワークスペースウィンドウにツールを展開する
		void ExpandDebugToolsInWorkspaceWindow
		(
			FrameRateScaler& frameRateScaler_,
			FrameController& frameController_
		);

	private:

		//FPSの計測と表示
		class FPSMonitor
		{
		public:
			//実デルタタイムからFPSを計測する
			void Measure(float deltaTime_);
			void Show();

		private:

			//保存するサンプリング数
			static constexpr UINT kHistorySize = 120;

			float history[kHistorySize] = {};
			int historyOffset{};
			float fps{};
			float updateTimer{};
			float averageFPS{};
			float minFPS{};
			std::vector<float> samples;
			//最初のフレームは初期化の時間を含むので計測しない
			bool isFirstFrame = true;
		};

		FPSMonitor fpsMonitor;
	};

	class MiniWindow
	{
	public:

		//ミニウィンドウにあるボタンの反応をもとにfpsを操作する
		void ManuplateFPS
		(
			FrameRateScaler& frameRateScaler_,
			DebugContextDiplomat& debugContextDiplomat_
		);

	private:

	};

	WorkspaceWindow workspaceWindow;
	MiniWindow miniWindow;
};
