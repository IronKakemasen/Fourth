#pragma once
#include "../ImGuiDebugger.h"
#include "../ImGuiInterface/ImGuiInterface.h"


//外部
#include "../../../../../../Assets/Shared/StructuredBufferLightData.h"

class GameObjectBehavior;
class CameraBehavior;
struct SoundDataAI;
template<Light::Type type>
class LightBehavior;
class Model;

template<typename T>
concept InspectableClass =
std::same_as<T, GameObjectBehavior> ||
std::same_as<T, Model> ||
std::same_as<T, SoundDataAI> ||
std::same_as<T, LightBehavior<Light::Type::kDirectionalLight>> ||
std::same_as<T, LightBehavior<Light::Type::kPointLight>> ||
std::same_as<T, LightBehavior<Light::Type::kSpotLight>>  ||
std::same_as<T, LightBehavior<Light::Type::kRectLight>>  ||

std::same_as<T, CameraBehavior>;


class DebugContext::ImGuiDebugger::InspectorWindow
{
public:

	InspectorWindow(NexusFieldProof proof_);

	void Show(std::pair<InspectorDealClasses, std::string> const& currentSelectTagName_);

	//他クラスでインスペクターウィンドウ設定の共有のため
	static inline char const* kWindowName = "--- Inspector ---";
	static constexpr ImGuiInterface::WindowAttach kWindowAttach = ImGuiInterface::WindowAttach::kNoCollapse | ImGuiInterface::WindowAttach::kNoResize | ImGuiInterface::WindowAttach::kNoMove;

	//指定したクラスが選択されているのなら名前が帰ってくる
	template<InspectableClass T>
	std::string WatchCurSelectName(AgentKey key_)
	{
		//現在選択しているクラスのタグと一致している場合は名前が帰ってくる
		if (curSelectTagName.first == InspectableClassTraits<T>::kTag)
		{
			return curSelectTagName.second;
		}

		return "";
	}

private:

	//ヒエラルキーウィンドウに表示したいクラスからタグへ
	template<typename DisplayClass>
	struct InspectableClassTraits;

	char const* NameTable(InspectorDealClasses type_)const;

	std::pair<InspectorDealClasses, std::string> curSelectTagName;

};


template<>
struct DebugContext::ImGuiDebugger::InspectorWindow::InspectableClassTraits<GameObjectBehavior>
{
	static constexpr InspectorDealClasses kTag = InspectorDealClasses::kGameObject;
};
template<>
struct DebugContext::ImGuiDebugger::InspectorWindow::InspectableClassTraits<CameraBehavior>
{
	static constexpr InspectorDealClasses kTag = InspectorDealClasses::kCamera;
};
template<>
struct DebugContext::ImGuiDebugger::InspectorWindow::InspectableClassTraits<SoundDataAI>
{
	static constexpr InspectorDealClasses kTag = InspectorDealClasses::kSound;
};
template<>
struct DebugContext::ImGuiDebugger::InspectorWindow::InspectableClassTraits<Model>
{
	static constexpr InspectorDealClasses kTag = InspectorDealClasses::kModel;
};
template<>
struct DebugContext::ImGuiDebugger::InspectorWindow::InspectableClassTraits<LightBehavior<Light::Type::kDirectionalLight>>
{
	static constexpr InspectorDealClasses kTag = InspectorDealClasses::kLight;
};
template<>
struct DebugContext::ImGuiDebugger::InspectorWindow::InspectableClassTraits<LightBehavior<Light::Type::kPointLight>>
{
	static constexpr InspectorDealClasses kTag = InspectorDealClasses::kLight;
};
template<>
struct DebugContext::ImGuiDebugger::InspectorWindow::InspectableClassTraits<LightBehavior<Light::Type::kSpotLight>>
{
	static constexpr InspectorDealClasses kTag = InspectorDealClasses::kLight;
};
template<>
struct DebugContext::ImGuiDebugger::InspectorWindow::InspectableClassTraits<LightBehavior<Light::Type::kRectLight>>
{
	static constexpr InspectorDealClasses kTag = InspectorDealClasses::kLight;
};








