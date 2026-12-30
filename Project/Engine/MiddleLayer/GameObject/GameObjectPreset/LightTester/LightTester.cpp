#include "PreCompileHeader.h"
#include "LightTester.h"
#include "GameObjectSpecification.h"


void LightTester::Update(SceneRuntimeInterface& sceneRuntimeInterface_)
{

}

void LightTester::Reset(SceneRuntimeInterface& sceneRuntimeInterface_)
{

}

void LightTester::Awake(SceneInitInterface& sceneInitInterface_)
{
	auto& gameObjInterface = sceneInitInterface_.RefSystem<SceneInitInterface::SystemTag::kGameObject>();
	auto& lightManipulator = gameObjInterface.AttachSystem<LightManipulator>(*this);
	
	auto* dirLight = gameObjInterface.CreateLight<Light::Type::kDirectionalLight>();
	dirLight->ChangeDir(Vector3(0.4f, -0.8f, 0.4f));
	dirLight->ChangeColor(Vector3(1.0f, 1.0f, 1.0f));
	dirLight->ChangeIntensity(2.0f);
	lightManipulator.AddLight(dirLight);
	
	auto* pointLightA = gameObjInterface.CreateLight<Light::Type::kPointLight>();
	pointLightA->ChangeWorldPos(Vector3(-10.0f, 5.0f, 0.0f));
	pointLightA->ChangeColor(Vector3(1.0f, 0.3f, 0.3f));
	pointLightA->ChangeIntensity(800.0f);
	pointLightA->ChangeRadius(40.0f);
	lightManipulator.AddLight(pointLightA);
	
	auto* pointLightB = gameObjInterface.CreateLight<Light::Type::kPointLight>();
	pointLightB->ChangeWorldPos(Vector3(10.0f, 5.0f, 0.0f));
	pointLightB->ChangeColor(Vector3(0.3f, 0.5f, 1.0f));
	pointLightB->ChangeIntensity(800.0f);
	pointLightB->ChangeRadius(40.0f);
	lightManipulator.AddLight(pointLightB);

	auto* rectLightA = gameObjInterface.CreateLight<Light::Type::kRectLight>();
	rectLightA->ChangeWorldPos({ 0.0f, 1.5f, -1.0f });
	rectLightA->ChangeColor({ 0.0f, 1.0f, 0.75f});
	lightManipulator.AddLight(rectLightA);

	auto* spotLightA = gameObjInterface.CreateLight<Light::Type::kSpotLight>();
	spotLightA->ChangeWorldPos({ 0.0f, 20.0f, 1.0f});
	spotLightA->ChangeColor({ 0.75f, 1.0f, 0.25f});
	lightManipulator.AddLight(spotLightA);

}

void LightTester::Start(SceneRuntimeInterface& sceneRuntimeInterface_)
{

}

void LightTester::Debug(SceneDebugInterface& debugInterface_)
{

}
