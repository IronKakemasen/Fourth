#pragma once
#include "SceneBehavior.h"


class TestScene : public SceneBehavior
{

public:

	//パブリックで
	TestScene(InstancingLicense license_) :SceneBehavior(license_) {}

	//ここの中でゲームオブジェクトの生成などの処理を書く。一発しか呼びません。
	//アクセス修飾子はどれでも
	virtual void Init()override;

};

