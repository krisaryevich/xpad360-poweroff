#pragma once

#include <stdexcept>

#include "Windows.h"
#include "XInput.h"

#define XINPUT_GAMEPAD_GUIDE                0x0400

// Wrapper for XInput.dll undocommented functions
class XInputLoader {
	using XInputGetStateEx_t = DWORD(WINAPI*)(DWORD dwUserIndex, XINPUT_STATE* pState);
	using XInputPowerOffController_t = DWORD(WINAPI*)(DWORD dwUserIndex);
public:
	// Throws a std::runtime_error if the library is not loaded.
	XInputLoader();
	~XInputLoader();
	XInputLoader(const XInputLoader&) = delete;
	XInputLoader& operator=(const XInputLoader&) = delete;

	// DWORD XInputGetStateEx(DWORD dwUserIndex, XINPUT_STATE* pState)
	// - Works the same as XInputGetState, but unmasks the XINPUT_GAMEPAD_GUIDE button.
	XInputGetStateEx_t			XInputGetStateEx = nullptr;

	// DWORD XInputGetStateEx(DWORD dwUserIndex)
	// - Power off the controller using dwUserIndex.
	XInputPowerOffController_t	XInputPowerOffController = nullptr;

protected:
	HMODULE m_DLL;

};