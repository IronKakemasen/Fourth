#pragma once
#include "GameObjectBehavior.h"


class LightTester : public GameObjectBehavior
{
public:

	LightTester(Local_CreateLicence licence_) :GameObjectBehavior(licence_) {};

private:

	virtual void Update(SceneRuntimeInterface& sceneRuntimeInterface_)override;
	virtual void Reset(SceneRuntimeInterface& sceneRuntimeInterface_)override;
	virtual void Awake(SceneInitInterface& sceneInitInterface_)override;
	virtual void Start(SceneRuntimeInterface& sceneRuntimeInterface_)override;
	virtual void Debug(SceneDebugInterface& debugInterface_)override;

};
