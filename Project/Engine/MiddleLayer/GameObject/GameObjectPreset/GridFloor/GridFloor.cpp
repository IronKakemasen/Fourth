#include "PreCompileHeader.h"
#include "GridFloor.h"

#include "GameObjectSpecification.h"

void GridFloor::Update(SceneRuntimeInterface& sceneRuntimeInterface_)
{
	auto& audio = sceneRuntimeInterface_.RefSystem<SceneRuntimeInterface::SystemTag::kAudio>();

	ChangeTile(sceneRuntimeInterface_);
}

void GridFloor::Reset(SceneRuntimeInterface& sceneRuntimeInterface_)
{

}

void GridFloor::Awake(SceneInitInterface& sceneInitInterface_)
{
	auto& fileLoad = sceneInitInterface_.RefSystem<SceneInitInterface::SystemTag::kFileLoad>();
	auto& gameObjInterface = sceneInitInterface_.RefSystem<SceneInitInterface::SystemTag::kGameObject>();

	RenderState renderState;
	renderState.blendModes.emplace_back(BlendMode::kOpaque);
	renderState.pass = Pass::kSceneOpaque;	
	renderState.cullMode = CullMode::kNone;
	renderState.meshType = MeshType::kStatic;
	renderState.materialTypes.emplace_back(Material::Type::kGridLine);
	renderState.materialTypes.emplace_back(Material::Type::kStandard);

	std::vector<RenderState> renderStates;
	renderStates.emplace_back(std::move(renderState));

	auto* plane = gameObjInterface.CreateModel<Model::MeshUpdateType::kStatic,Materials::UpdateType::kStatic>
		("Plane200x200Obj", renderStates, 1, "GridFloor")[0];
	

	auto& modelManipulator = gameObjInterface.AttachSystem<ModelManipulator>(*this);
	modelManipulator.AddModel(plane);

	plane->RefMaterials(0).GetPtr < Material::Type::kStandard>()->ChangeColor({ 0.125f,0.125f,0.125f,1.0f});

	auto& trans = gameObjInterface.AttachSystem<Transform>(*this);
	modelManipulator.RefTarget(0).FindParent(trans);

}

void GridFloor::ChangeTile(SceneRuntimeInterface& sceneRuntimeInterface_)
{
	auto& input = sceneRuntimeInterface_.RefSystem<SceneRuntimeInterface::SystemTag::kInput>();

	if (input.Action("ChangeTile"))
	{
		curMaterial++;
		if (curMaterial > (UINT)Material::Type::kGridLine)
		{
			curMaterial = 0;
		}

		auto* modelManipulator = GetSystemPtr<ModelManipulator>();

		modelManipulator->RefTarget(0).ChangeMaterialType(Material::Type(curMaterial));
	}

}

void GridFloor::Start(SceneRuntimeInterface& sceneRuntimeInterface_)
{

}


void GridFloor::Debug(SceneDebugInterface& debugInterface_)
{
	auto& imguiInterface = debugInterface_.RefSystem<SceneDebugInterface::SystemTag::kImgui>();

}


