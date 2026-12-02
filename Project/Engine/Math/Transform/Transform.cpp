#include "Transform.h"
#include "ImGuiInterface.h"


void Transform::Debug()
{
	if (ImGuiInterface::TreeNodeBool("Transform"))
	{
		ImGuiInterface::DragVector3("Position", pos);
		ImGuiInterface::DragVector3("LookDirection", lookDir);
		ImGuiInterface::DragVector3("Rotation", rotation);
		ImGuiInterface::DragVector3("Scale", scale);
		ImGuiInterface::Slider("RotationCoe", rotationInterpolationCoe, 0.0f, 1.0f);

		ImGuiInterface::Text("===-- WorldMatrix --===");
		ImGuiInterface::Separator();
		for (UINT i = 0;i < 4;++i)
		{
			ImGuiInterface::TextFormatable
			(
				"%.2f,%.2f,%.2f,%.2f",
				worldMatrix.data.m[i][0],
				worldMatrix.data.m[i][1],
				worldMatrix.data.m[i][2],
				worldMatrix.data.m[i][3]
			);
		}
		ImGuiInterface::Separator();

		ImGuiInterface::TreePop();

		//フォーカスしている間は、トランスフォームのダーティフラグを常にオンにする
		NotifyChanged();
		needRotationUpdate = true;

	}

}
