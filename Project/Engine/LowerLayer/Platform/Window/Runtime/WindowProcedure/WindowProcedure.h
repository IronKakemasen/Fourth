#pragma once
#include "../../WindowContext.h"

class WindowContext::WindowProcedure
{
	friend class Builder;
	static LRESULT CALLBACK WndProc(HWND hWnd_, UINT msg_, WPARAM wParam_, LPARAM lParam_);
};

