#include "Windows.h"
#include "XInputLoader.hpp"
#include "ControllerSlot.hpp"

int APIENTRY WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nShowCmd)
{
	Config cfg;
	cfg.pollIntervalMs = 200;
	cfg.idlePollIntervalMs = 1000;
	cfg.holdIntervalMs = 1000;

	int error_code = 0;

	try {
		std::shared_ptr<XInputLoader> xinputLoader = std::make_shared<XInputLoader>();

		HANDLE timerQueue = CreateTimerQueue();
		if (!timerQueue)
			throw std::runtime_error("CreateTimerQueue failure");

		ControllerSlot slot0(0, timerQueue, xinputLoader, cfg);
		ControllerSlot slot1(1, timerQueue, xinputLoader, cfg);
		ControllerSlot slot2(2, timerQueue, xinputLoader, cfg);
		ControllerSlot slot3(3, timerQueue, xinputLoader, cfg);

		Sleep(INFINITE);
	}
	catch (const std::runtime_error& error) {
		MessageBoxA(
			NULL,
			error.what(),
			"xpad360-poweroff",
			MB_OK | MB_ICONERROR
		);
		error_code = 1;
	}

	return error_code;
}