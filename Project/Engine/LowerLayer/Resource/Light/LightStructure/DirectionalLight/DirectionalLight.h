#pragma once
#include "../LightBehavior.h"


class DirectionalLight : public LightBehavior<Light::Type::kDirectionalLight>
{
	friend class LightManipulator;
	friend class LightContext;

public:

	DirectionalLight(Local_CreateLicence licence_);
	
	//向きを変更する
	void ChangeDir(Vector3 const& dst_);
	
	//色を変更する
	void ChangeColor(Vector3 const& dst_);
	
	//ライトの強さを変更する
	void ChangeIntensity(float dst_);
	
	//オン・オフを切り替える
	void ChangeIsActive(bool dst_);

private:
	virtual void Debug()override;
	virtual bool IsActive()const override;

};
