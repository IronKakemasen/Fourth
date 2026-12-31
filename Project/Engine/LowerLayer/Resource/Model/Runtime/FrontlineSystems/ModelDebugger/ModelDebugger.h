#pragma once
#include "../ModelFrontlineSystems.h"



class ModelContext::FrontlineSystems::ModelDebugger
{
	class HierarchyWindow
	{
	public:

		//ヒエラルキーウィンドウにモデルの名前を登録
		void RegisterModelName
		(
			ModelContainer& modelContainer_,
			DebugContextDiplomat& debugContextDiplomat_
		);
	};

	class InspectorWindow
	{
	public:

		//ヒエラルキーでフォーカスされているモデルのパラメーターをインスペクターに表示
		void ShowModelParamInInspectorWindow
		(
			ModelContainer& modelContainer_,
			DebugContextDiplomat& debugContextDiplomat_
		);

	private:

		void FindFocusedModel(ModelContainer& modelContainer_, std::string const& dstName_);
		void DebugModel();

		Model* focusedModel = nullptr;
		std::string focusedModelName;
	};

public:

	ModelDebugger(NexusFieldProof proof_);

	void Debug
	(
		ModelContainer& modelContainer_,
		DebugContextDiplomat& debugContextDiplomat_
	);

private:

	HierarchyWindow hierarchyWindow;
	InspectorWindow inspectorWindow;
};
