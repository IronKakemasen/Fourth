#pragma once
#include "../ImGuiDebugger.h"


class DebugContext::ImGuiDebugger::SceneViewWindow
{
public:

	SceneViewWindow(NexusFieldProof proof_);

	void Show(D3D12_GPU_DESCRIPTOR_HANDLE finalColorBufferGpuHandle_);

private:

	static inline char const* kWindowName = "--- SceneView ---";

};

