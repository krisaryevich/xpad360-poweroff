#include "XInputLoader.hpp"

XInputLoader::XInputLoader()
{
	// Libraries containing undocumented functions
	for (auto dllName : { L"xinput1_4.dll", L"xinput1_3.dll" }) {
		m_DLL = LoadLibraryExW(dllName, nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
		if (m_DLL)
			break;
	}
	if (!m_DLL)
		throw std::runtime_error("Supported DLLs not found");

	// Loading undocumented functions by their ordinals
	XInputGetStateEx = reinterpret_cast<XInputGetStateEx_t>(GetProcAddress(m_DLL, MAKEINTRESOURCEA(100)));
	XInputPowerOffController = reinterpret_cast<XInputPowerOffController_t>(GetProcAddress(m_DLL, MAKEINTRESOURCEA(103)));
	if (!XInputGetStateEx || !XInputPowerOffController)
		throw std::runtime_error("Undocumented exports not found");
}
XInputLoader::~XInputLoader()
{
	if (m_DLL)
		FreeLibrary(m_DLL);
}