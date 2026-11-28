#include "Common.hpp"

#include "XInputLoader.hpp"
#include "ControllerSlot.hpp"
#include "Window.hpp"
#include "TrayIcon.hpp"
#include "DeviceArrivalWatcher.hpp"

constexpr GUID deviceHid{ 0x4D1E55B2, 0xF16F, 0x11CF, { 0x88,0xCB,0x00,0x11,0x11,0x00,0x00,0x30 } };

int APIENTRY WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nShowCmd)
{
	Config cfg;

	HANDLE mutex = CreateMutexW(nullptr, TRUE, L"Local\\xpad360-poweroff");
	if (GetLastError() == ERROR_ALREADY_EXISTS) {
		MessageBoxA(
			NULL,
			"The application is already running",
			APPLICATION_NAMEA,
			MB_OK | MB_ICONERROR
		);
		return 1;
	}

	try {
		std::shared_ptr<XInputLoader> xinputLoader = std::make_shared<XInputLoader>();

		HANDLE timerQueue = CreateTimerQueue();
		if (!timerQueue)
			throw std::runtime_error("CreateTimerQueue failure");

		Window window(hInstance);

		std::shared_ptr<TrayIcon> trayIcon = std::make_shared<TrayIcon>(window.GetHWND());
		window.RegisterWndProcHandler(trayIcon);

		ControllerSlot slot0(0, timerQueue, xinputLoader, cfg);
		ControllerSlot slot1(1, timerQueue, xinputLoader, cfg);
		ControllerSlot slot2(2, timerQueue, xinputLoader, cfg);
		ControllerSlot slot3(3, timerQueue, xinputLoader, cfg);

		while (window.PumpMessages());
	}
	catch (const std::exception& error) {
		MessageBoxA(
			NULL,
			error.what(),
			APPLICATION_NAMEA,
			MB_OK | MB_ICONERROR
		);
		return 1;
	}

	return 0;
}