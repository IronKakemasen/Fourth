#include "Transform.h"
#include "ImGuiInterface.h"


void Transform::Debug()
{
    if (ImGuiInterface::TreeNodeBool("Transform"))
    {
        ImGuiInterface::Text("Transform Parameters");
        ImGuiInterface::Separator();

        ImGuiInterface::DragVector3("Position", pos);
        ImGuiInterface::DragVector3("LookDirection", lookDir);
        ImGuiInterface::DragVector3("Rotation", rotation);
        ImGuiInterface::DragVector3("Scale", scale);

        ImGuiInterface::Separator();

        ImGuiInterface::Text("Rotation Settings");

        ImGuiInterface::Slider
        (
            "RotationCoe",
            rotationInterpolationCoe,
            0.0f,
            1.0f
        );

        ImGuiInterface::Separator();

        if (ImGuiInterface::TreeNodeBool("World Matrix"))
        {
            for (UINT i = 0; i < 4; ++i)
            {
                ImGuiInterface::TextFormatable(
                    "%.2f,  %.2f,  %.2f,  %.2f",
                    worldMatrix.data.m[i][0],
                    worldMatrix.data.m[i][1],
                    worldMatrix.data.m[i][2],
                    worldMatrix.data.m[i][3]
                );
            }

            ImGuiInterface::TreePop();
        }

        ImGuiInterface::TreePop();

        //フォーカスしている間は、トランスフォームのダーティフラグを常にオンにする
        NotifyChanged();
        needRotationUpdate = true;
    }
}
