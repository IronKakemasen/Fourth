#include "PreCompileHeader.h"
#include "CameraBehavior.h"
#include "CameraTransform/CameraTransform.h"
#include "CameraDesc/CameraDesc.h"


CameraBehavior::CameraBehavior(InstantiateLicence licence_)
{
	trans = std::make_unique<CameraTransform>(licence_);
}

void CameraBehavior::Init(std::optional<CameraDesc> const& desc_)
{
	trans->SetDesc(desc_);
}

CameraBehavior::~CameraBehavior() = default;

CameraBehavior::CameraTransform& CameraBehavior::RefTransform()
{
	return *trans;
}

void CameraBehavior::UpdateMatrices()
{
	trans->UpdateMatrices();
}

void CameraBehavior::Clear()
{
	trans->Clear();
}

void CameraBehavior::BeChild(Transform* parent_)
{
	ErrorMessageOutput::Assert::DetectError
	(
		parent_,
		"親がヌルポインターだぜ",
		"CameraBehavior.cpp"
	);

	trans->BeChild(parent_);
}

void CameraBehavior::Follow(Transform* followTarget_)
{
	ErrorMessageOutput::Assert::DetectError
	(
		followTarget_,
		"追跡先がヌルポインターだぜ",
		"CameraBehavior.cpp"
	);

	trans->Follow(followTarget_);
}


StructuredBufferCameraData::CameraDataCPUGPU CameraBehavior::OutCameraData()const
{
	auto const& base = trans->WatchBase();
	auto const& matrices = trans->WatchMatrices();
	auto const worldPos = trans->WatchWorldPosition();

	return StructuredBufferCameraData::CameraDataCPUGPU
	{
		matrices.view,
		matrices.proj,
		matrices.viewProj,
		Vector4<float>{worldPos.data.x,worldPos.data.y,worldPos.data.z,1.0f},
		Vector4<float>{base.lookDir.data.x,base.lookDir.data.y,base.lookDir.data.z,0.0f}
	};

}

void CameraBehavior::DebugCameraTransform()
{
	trans->Debug();
}

