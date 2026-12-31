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

		void ShowLightParamInInspectorWindow
		(
			LightContainer& lightContainer_,
			DebugContextDiplomat& debugContextDiplomat_
		);


	private:

		void FindFocusedLight(LightContainer& lightContainer_, std::string const& dstName_);
		void DebugLights();

		LightInterface* focusedLight = nullptr;
		std::string focusedLightName;

	};


public:

	LightDebugger(NexusFieldProof proof_);

	void Debug(LightContainer& lightContainer_,DebugContextDiplomat& debugContextDiplomat_);

private:

	HierarchyWindow hierarchyWindow;
	InspectorWindow inspectorWindow;
};

