#include "PreCompileHeader.h"
#include "GridFloor.h"

#include "GameObjectSpecification.h"

void GridFloor::Update(SceneRuntimeInterface& sceneRuntimeInterface_)
{
	auto& audio = sceneRuntimeInterface_.RefSystem<SceneRuntimeInterface::SystemTag::kAudio>();
	auto& input = sceneRuntimeInterface_.RefSystem<SceneRuntimeInterface::SystemTag::kInput>();

	static bool b{};
	if (!b)
	{
		b = true;
		//audio.PlayBGM("440_BPM180");
		audio.PlaySE("yoroshiku");

	}

}

//ゲームオブジェクトのリセットに使用。シーンが切り替わった時に呼ばれる
void GridFloor::Reset(SceneRuntimeInterface& sceneRuntimeInterface_)
{

}

//実質、コンストラクタの代わり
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

	auto& trans = gameObjInterface.AttachSystem<Transform>(*this);
	modelManipulator.RefTarget(0).FindParent(trans);

}

//更新処理の直前に呼ばれる。他のゲームオブジェクトはこの時点で生成されているので
//検索などはできる
void GridFloor::Start(SceneRuntimeInterface& sceneRuntimeInterface_)
{

}


void GridFloor::Debug(SceneDebugInterface& debugInterface_)
{
	auto& imguiInterface = debugInterface_.RefSystem<SceneDebugInterface::SystemTag::kImgui>();

}


