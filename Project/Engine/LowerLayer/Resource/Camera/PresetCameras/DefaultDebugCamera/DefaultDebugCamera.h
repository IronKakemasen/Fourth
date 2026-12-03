#pragma once
#include "../../CameraStructure/CameraBehavior.h"

class DefaultDebugCamera :public CameraBehavior
{
public:

	DefaultDebugCamera(InstantiateLicence licence_) :CameraBehavior(licence_) {}

	virtual void Update()override;

};

