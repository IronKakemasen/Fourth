#include "PreCompileHeader.h"
#include "CameraTransform.h"
#include "../CameraDesc/CameraDesc.h"



//外部
#include "../../../../../Math/Transform/Transform.h"

#include "ImGuiInterface.h"


namespace
{
	auto const fileName = "CameraTransform.cpp";
}

CameraBehavior::CameraTransform::CameraTransform(InstantiateLicence licence_)
{

}

void CameraBehavior::CameraTransform::SetDesc(std::optional<CameraDesc> const& desc_)
{
	if (desc_.has_value())
	{
		cameraDesc = std::make_unique<CameraDesc>(*desc_);
		base.pos = cameraDesc->pos;
		base.rotationZ = cameraDesc->rotationZ;
		base.lookDir = cameraDesc->lookDir;
		base.rotationInterpolationCoe = cameraDesc->rotationInterpolationCoe;

		projection.farClip = cameraDesc->farClip;
		projection.nearClip = cameraDesc->nearClip;
		projection.fovY = cameraDesc->fovY;
		projection.aspectRatio = cameraDesc->aspectRatio;
	}
}

void CameraBehavior::CameraTransform::Clear()
{
	if (!cameraDesc)
	{
		base.pos = {};
		base.rotationZ = {};
		base.lookDir = { 0,0,1 };
		base.rotationInterpolationCoe = 1.0f;

		projection.farClip = 1000.0f;
		projection.nearClip = 0.1f;
		projection.fovY = MathConstants::kPi * MathConstants::kHalf;
		projection.aspectRatio = (float)ProjectConfig::Window::Width() / (float)ProjectConfig::Window::Height();
	}
	else
	{
		base.pos = cameraDesc->pos;
		base.rotationZ = cameraDesc->rotationZ;
		base.lookDir = cameraDesc->lookDir;
		base.rotationInterpolationCoe = cameraDesc->rotationInterpolationCoe;

		projection.farClip = cameraDesc->farClip;
		projection.nearClip = cameraDesc->nearClip;
		projection.fovY = cameraDesc->fovY;
		projection.aspectRatio = cameraDesc->aspectRatio;
	}

	base.quaternion.Identity();

	matrices.view = Matrix4x4{};
	matrices.proj = Matrix4x4{};
	matrices.viewProj = Matrix4x4{};
}


void CameraBehavior::CameraTransform::UpdateMatrices()
{
	//回転クォータニオンの更新
	RotationUpdate();

	//位置行列
	matrices.world = Matrix4x4::CreateTranslation(base.pos);

	//回転・位置行列
	matrices.world = base.quaternion.GetRotateMatrix().GetMultiply(matrices.world);

	//ペアレント化しているなら
	if (base.parent) matrices.world = matrices.world.GetMultiply(base.parent->WatchWorldMatrix());

	//view
	matrices.view = matrices.world.GetInversed();
	
	//proj
	UpdateProjectionMatrixReverseZ();

	//viewProj
	matrices.viewProj = matrices.view.GetMultiply(matrices.proj);
}

void CameraBehavior::CameraTransform::UpdateProjectionMatrixReverseZ()
{
	const float cotTheta{ 1.0f / tanf(projection.fovY * MathConstants::kHalf) };
	const float inv_frustumHeight{ 1.0f / (projection.nearClip - projection.farClip) };

	matrices.proj = Matrix4x4
	{
		cotTheta / projection.aspectRatio, 0.0f, 0.0f, 0.0f,
		0.0f, cotTheta, 0.0f, 0.0f,
		0.0f, 0.0f, projection.nearClip * inv_frustumHeight, 1.0f,
		0.0f, 0.0f, -projection.farClip * projection.nearClip * inv_frustumHeight, 0.0f,
	};

}

//回転更新処理
void CameraBehavior::CameraTransform::RotationUpdate()
{
	base.lookDir = base.lookDir.GetNormalized();
	base.lookDir.data.y = Comparison::Clamp(base.lookDir.data.y, -0.99f, 0.99f);

	//次の回転クォータニオン
	Quaternion nextQuaternion = Quaternion::CreateQuaternion(base.lookDir);

	//rotationに値が入って入れば
	if (std::fabsf(base.rotationZ) > 0.0f)
	{
		nextQuaternion = nextQuaternion.Multiply
		(
			Quaternion::CreateQuaternion({ 0.0f,0.0f,1.0f }, base.rotationZ)
		);
	}

	//回転補完
	base.quaternion = base.quaternion.Slerp(nextQuaternion, base.rotationInterpolationCoe);

}

void CameraBehavior::CameraTransform::BeChild(Transform* parent_)
{
	ErrorMessageOutput::Assert::DetectError
	(
		!base.followTarget,
		"ペアレント化とポジションフォローは同時に設定できないぜ",
		fileName
	);

	base.parent = parent_;
}

void CameraBehavior::CameraTransform::Follow(Transform const* followTarget_)
{
	ErrorMessageOutput::Assert::DetectError
	(
		!base.parent,
		"ペアレント化とポジションフォローは同時に設定できないぜ",
		fileName
	);

	base.followTarget = followTarget_;
}

Vector3 CameraBehavior::CameraTransform::WatchFollowTargetWorldPos()const
{
	if (!base.followTarget) return {};

	return base.followTarget->WatchWorldPos();
}


void CameraBehavior::CameraTransform::TranslatePosition(const Vector3& dstPos_)
{
	base.pos = dstPos_;
}

void CameraBehavior::CameraTransform::LookAt(const Vector3& dstDirection_)
{
	base.lookDir = dstDirection_;
}

void CameraBehavior::CameraTransform::RotateZ(float dstRotation_)
{
	base.rotationZ = dstRotation_;
}

void CameraBehavior::CameraTransform::RotationInterpolationCoe(float dst_)
{
	base.rotationInterpolationCoe = dst_;
}

void CameraBehavior::CameraTransform::FovY(float dst_)
{
	projection.fovY = dst_;
}

Vector3 const& CameraBehavior::CameraTransform::WatchLookDir()const
{
	return base.lookDir;
}

Vector3 const& CameraBehavior::CameraTransform::WatchPos()const
{
	return base.pos;
}

void CameraBehavior::CameraTransform::Debug()
{
	ImGuiInterface::Text("Relations");

	ImGuiInterface::BulletText("Follow Target: ");

	ImGuiInterface::SameLine();
	ImGuiInterface::TextFormatable
	(
		"%s",
		base.followTarget ? "Exists" : "None..."
	);

	ImGuiInterface::BulletText("Parent: ");

	ImGuiInterface::SameLine();
	ImGuiInterface::TextFormatable
	(
		"%s",
		base.parent ? "Exists" : "None..."
	);

	ImGuiInterface::Separator();
	ImGuiInterface::Separator();

	if (ImGuiInterface::TreeNodeBool("Transform"))
	{
		ImGuiInterface::DragVector3("Position", base.pos, 0.025f);
		ImGuiInterface::DragVector3("LookDirection", base.lookDir, 0.01f);

		float rotationZ = base.rotationZ * MathConstants::kRadian;

		ImGuiInterface::Slider("Rotation Z", rotationZ, -180.0f, 180.0f);

		base.rotationZ = rotationZ * MathConstants::kInv_Radian;

		ImGuiInterface::Slider
		(
			"RotationCoe",
			base.rotationInterpolationCoe,
			0.0f,
			1.0f
		);

		ImGuiInterface::Separator();

		ImGuiInterface::TextFormatable
		(
			"World Position : %.2f, %.2f, %.2f",
			WatchWorldPosition().data.x,
			WatchWorldPosition().data.y,
			WatchWorldPosition().data.z
		);

		ImGuiInterface::TreePop();
	}

	if (ImGuiInterface::TreeNodeBool("Projection Settings"))
	{
		ImGuiInterface::Text("Clip Settings");

		ImGuiInterface::Slider
		(
			"Near Clip",
			projection.nearClip,
			0.01f,
			100.0f
		);

		ImGuiInterface::Slider
		(
			"Far Clip",
			projection.farClip,
			projection.nearClip + 0.01f,
			10000.0f
		);

		ImGuiInterface::Separator();

		ImGuiInterface::Text("Lens Settings");

		float fovY = projection.fovY * MathConstants::kRadian;

		ImGuiInterface::Slider
		(
			"FOV",
			fovY,
			1.0f,
			179.0f
		);

		projection.fovY = fovY * MathConstants::kInv_Radian;

		ImGuiInterface::Slider
		(
			"Aspect Ratio",
			projection.aspectRatio,
			0.1f,
			5.0f
		);

		ImGuiInterface::TreePop();
	}


	if (ImGuiInterface::TreeNodeBool("Matrices"))
	{
		ImGuiInterface::OutputMatrix4x4("World Matrix", matrices.world);
		ImGuiInterface::OutputMatrix4x4("View Matrix", matrices.view);
		ImGuiInterface::OutputMatrix4x4("Projection Matrix", matrices.proj);
		ImGuiInterface::OutputMatrix4x4("ViewProjection Matrix", matrices.viewProj);

		ImGuiInterface::TreePop();
	}
}
