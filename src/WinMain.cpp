#include <string>
#include <format>

#include "Windows.h"
#include "XInputLoader.hpp"

int APIENTRY WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nShowCmd)
{
	int error_code = 0;

	try {
		XInputLoader xinputLoader;

		xinputLoader.XInputPowerOffController(0);
	}
	catch (const std::runtime_error& error) {
		OutputDebugString(std::format("Error caught: {}!\n", error.what()).c_str());
		error_code = 1;
	}

	return error_code;
}