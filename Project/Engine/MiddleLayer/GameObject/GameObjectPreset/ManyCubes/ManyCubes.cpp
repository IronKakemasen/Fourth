#include "PreCompileHeader.h"
#include "ManyCubes.h"
#include "GameObjectSpecification.h"

void ManyCubes::Update(SceneRuntimeInterface& sceneRuntimeInterface_)
{
	auto& frame = sceneRuntimeInterface_.RefSystem<SceneRuntimeInterface::SystemTag::kFrame>();

	float scaledDelta = frame.WatchScaledDeltaTime();
	auto* manipulator = GetSystemPtr<ModelManipulator>();
	auto const& curRotation = manipulator->RefTarget(0).RefTransform(0).WatchRotation();

	for (UINT i{};i < 3;++i)
	{
		for (UINT k{};k < 3;++k)
		{
			manipulator->RefTarget(i * 3 + k).RefTransform(0).Rotate
			(
				curRotation + rotateSpeed * scaledDelta
			);
		}
	}

}

void ManyCubes::Reset(SceneRuntimeInterface& sceneRuntimeInterface_)
{

}

void ManyCubes::Awake(SceneInitInterface& sceneInitInterface_)
{
	auto& fileLoad = sceneInitInterface_.RefSystem<SceneInitInterface::SystemTag::kFileLoad>();
	auto& gameObjInterface = sceneInitInterface_.RefSystem<SceneInitInterface::SystemTag::kGameObject>();

	RenderState renderState;
	renderState.blendModes.emplace_back(BlendMode::kOpaque);
	renderState.pass = Pass::kSceneOpaque;
	renderState.cullMode = CullMode::kBack;
	renderState.meshType = MeshType::kStatic;
	renderState.materialTypes.emplace_back(Material::Type::kStandard);

	std::vector<RenderState> renderStates;
	renderStates.emplace_back(std::move(renderState));

	auto cubes = gameObjInterface.CreateModel<Model::MeshUpdateType::kDynamic, Materials::UpdateType::kDynamic>
		("CubeGltf", renderStates, 9, "Cube");

	auto& modelManipulator = gameObjInterface.AttachSystem<ModelManipulator>(*this);
	modelManipulator.AddModels(cubes);

	Vector2 space = { 2.5f,2.5f };
	for (UINT i{};i < 3;++i)
	{
		for (UINT k{};k < 3;++k)
		{
			modelManipulator.RefTarget(i * 3 + k).RefTransform(0).TranslatePosition
			(
				{ space.x * (-1.0f + float(i)), space.y * (1.0f + float(k))  - 1.25f, 3.0f }
			);
		}
	}

	{
		RenderState transparentState;
		transparentState.blendModes.emplace_back(BlendMode::kAdditive);
		transparentState.pass = Pass::kSceneTransparent;
		transparentState.cullMode = CullMode::kBack;
		transparentState.meshType = MeshType::kStatic;
		transparentState.materialTypes.emplace_back(Material::Type::kTransparent);

		std::vector<RenderState> transparentStates;
		transparentStates.emplace_back(std::move(transparentState));

		auto transparentCubes = gameObjInterface.CreateModel<Model::MeshUpdateType::kDynamic, Materials::UpdateType::kDynamic>
			("CubeGltf", transparentStates, 9, "TransparentCube");

		modelManipulator.AddModels(transparentCubes);

		float const offsetX = -7.5f;
		UINT const baseIndex = 9;
		for (UINT i{};i < 3;++i)
		{
			for (UINT k{};k < 3;++k)
			{
				modelManipulator.RefTarget(baseIndex + i * 3 + k).RefTransform(0).TranslatePosition
				(
					{ offsetX + space.x * (-1.0f + float(i)), space.y * (1.0f + float(k)) - 1.25f, 3.0f }
				);
			}
		}
	}

}

void ManyCubes::Start(SceneRuntimeInterface& sceneRuntimeInterface_)
{

}


void ManyCubes::Debug(SceneDebugInterface& debugInterface_)
{
	auto& imguiInterface = debugInterface_.RefSystem<SceneDebugInterface::SystemTag::kImgui>();

}


