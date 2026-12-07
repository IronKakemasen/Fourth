#include "PreCompileHeader.h"
#include "InputSetupper.h"
#include "../KeyBoard/KeyBoard.h"


//外部
#include <dinput.h>
#pragma comment(lib,"dinput8.lib")

#include "../../../../Core/Window/WindowContextDiplomat/WindowContextDiplomat.h"
#include "../../../../Core/Window/WindowContextDiplomat/WindowContextToolLender/WindowContextToolLender.h"
#include "../../../../Core/Window/WindowContextDiplomat/WindowContextToolLender/WindowContextToolLenderLicences.h"


namespace
{
	auto const fileName = "InputSetupper.cpp";
}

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
	ErrorMessageOutput::Abort::DetectError
	(
		SUCCEEDED(hr),
		"キーボードクラス作成時のDirectInput8Create()で失敗",
		fileName
	);

	//キーボードデバイスの生成
	hr = directInput->CreateDevice(GUID_SysKeyboard, &inputDevice, NULL);
	ErrorMessageOutput::Abort::DetectError
	(
		SUCCEEDED(hr),
		"キーボードクラス作成時のCreateDevice()で失敗",
		fileName
	);

	//入力データ形式のセット
	hr = inputDevice->SetDataFormat(&c_dfDIKeyboard);
	ErrorMessageOutput::Abort::DetectError
	(
		SUCCEEDED(hr),
		"キーボードクラス作成時のSetDataFormat()で失敗",
		fileName
	);

	//排他制御レベルのセット
	hr = inputDevice->SetCooperativeLevel
	(
		hwnd, 
		DISCL_FOREGROUND | DISCL_NONEXCLUSIVE | DISCL_NOWINKEY
	);
	ErrorMessageOutput::Abort::DetectError
	(
		SUCCEEDED(hr),
		"キーボードクラス作成時のSetCooperativeLevel()で失敗",
		fileName
	);

	return std::make_unique<KeyBoard>
	(
		proof_,
		directInput,
		inputDevice
	);

}
