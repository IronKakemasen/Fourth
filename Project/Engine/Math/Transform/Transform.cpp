#include "Transform.h"
#include "ImGuiInterface.h"


void Transform::Debug()
{
    if (ImGuiInterface::TreeNodeBool("Transform"))
    {
        ImGuiInterface::DragVector3("Position", pos, 0.025f);
        ImGuiInterface::DragVector3("LookDirection", lookDir);
        ImGuiInterface::DragVector3("Rotation", rotation);
        ImGuiInterface::DragVector3("Scale", scale);

        ImGuiInterface::Slider
        (
            "RotationCoe",
            rotationInterpolationCoe,
            0.0f,
            1.0f
        );

        ImGuiInterface::Separator();

        ImGuiInterface::OutputMatrix4x4("World Matrix", worldMatrix);

        ImGuiInterface::TreePop();

        //フォーカスしている間は、トランスフォームのダーティフラグを常にオンにする
        NotifyChanged();
        needRotationUpdate = true;
    }
}
