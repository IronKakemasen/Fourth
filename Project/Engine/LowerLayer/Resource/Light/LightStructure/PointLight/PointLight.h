#pragma once
#include "../LightBehavior.h"

class PointLight : public LightBehavior<Light::Type::kPointLight>
{
	friend class LightManipulator;
	friend class LightContext;

public:

	PointLight(Local_CreateLicence licence_);
	
	//ワールド座標変更
	void ChangeWorldPos(Vector3 const& dst_);

	//色を変更する
	void ChangeColor(Vector3 const& dst_);
	
	//ライトの強さを変更する
	void ChangeIntensity(float dst_);
	
	//オン・オフを切り替える
	void ChangeIsActive(bool dst_);

	//ライトの届く半径を変更する
	void ChangeRadius(float dst_);

private:
	virtual void Debug()override;
	virtual bool IsActive()const override;

};
