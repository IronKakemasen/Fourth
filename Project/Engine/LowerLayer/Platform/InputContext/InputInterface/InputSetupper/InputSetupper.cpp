#include "PreCompileHeader.h"
#include "InputSetupper.h"
#include "../KeyBoard/KeyBoard.h"


//外部
#include <dinput.h>
#pragma comment(lib,"dinput8.lib")

#include "../../../../Core/Window/WindowContextDiplomat/WindowContextDiplomat.h"
#include "../../../../Core/Window/WindowContextDiplomat/WindowContextToolLender/WindowContextToolLender.h"
#include "../../../../Core/Window/WindowContextDiplomat/WindowContextToolLender/WindowContextToolLenderLicences.h"


std::unique_ptr<InputContext::InputInterface::KeyBoard> InputContext::InputInterface::Setupper::SetupKeyBoard
(
	NexusFieldProof proof_,
	WindowContextDiplomat& windowContextDiplomat_
)
{
	//HWNDとHINSTANCEを借りる
	auto& toolLender = windowContextDiplomat_.Access<WindowContext::ToolLender>();
	auto& hwnd = toolLender.Lend<HWND>(WindowContext::ToolLender::LicenceType<HWND>{});
	auto& hinstance = toolLender.Lend<HINSTANCE>(WindowContext::ToolLender::LicenceType<HINSTANCE>{});


	IDirectInput8* directInput = nullptr;
	IDirectInputDevice8* inputDevice = nullptr;

	//DirectInputの初期化
	HRESULT hr = DirectInput8Create
	(
		hinstance,
		DIRECTINPUT_VERSION, 
		IID_IDirectInput8,
		(void**)&directInput, 
		nullptr
	);

	//キーボードデバイスの生成
	hr = directInput->CreateDevice(GUID_SysKeyboard, &inputDevice, NULL);

	//入力データ形式のセット
	hr = inputDevice->SetDataFormat(&c_dfDIKeyboard);

	//排他制御レベルのセット
	hr = inputDevice->SetCooperativeLevel
	(
		hwnd, 
		DISCL_FOREGROUND | DISCL_NONEXCLUSIVE | DISCL_NOWINKEY
	);

	return std::make_unique<KeyBoard>
	(
		proof_,
		directInput,
		inputDevice
	);

}
