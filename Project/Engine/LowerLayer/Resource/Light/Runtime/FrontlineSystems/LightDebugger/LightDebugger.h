#pragma once
#include "../LightFrontlineSystems.h"

class LightContext::FrontlineSystems::LightDebugger
{
	class HierarchyWindow
	{
	public:

		//ヒエラルキーウィンドウにライトの名前を登録
		void RegisterLightName(LightContainer& lightContainer_, DebugContextDiplomat& debugContextDiplomat_);

	};

	class InspectorWindow
	{
	public:


	private:

	};


public:

	LightDebugger(NexusFieldProof proof_);

	void Debug(LightContainer& lightContainer_,DebugContextDiplomat& debugContextDiplomat_);

private:

	HierarchyWindow hierarchyWindow;
	InspectorWindow inspectorWindow;
};

