#pragma once

#include "Window.hpp"
#include <dbt.h>
#include <functional>

class DeviceArrivalWatcher : public WindowProcBased {
public:
	using Callback = VOID (*)(LPVOID param);
	DeviceArrivalWatcher(GUID deviceGuid, HWND hWnd, Callback onChange, LPVOID param);
	~DeviceArrivalWatcher() override;
	DeviceArrivalWatcher(const DeviceArrivalWatcher&) = delete;
	DeviceArrivalWatcher& operator=(const DeviceArrivalWatcher&) = delete;

protected:
	std::optional<LRESULT> WndProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam) override;

	HWND m_hWnd{};
	Callback m_onChange{};
	LPVOID m_param{};
	HDEVNOTIFY m_hDevNotify{};

};
