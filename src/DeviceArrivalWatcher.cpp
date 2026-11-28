#include "DeviceArrivalWatcher.hpp"

namespace {
    constexpr UINT_PTR kDebounceTimerId = 0xDC01;
}

DeviceArrivalWatcher::DeviceArrivalWatcher(GUID deviceGuid, HWND hWnd, Callback onChange, LPVOID param) : m_hWnd(hWnd), m_onChange(onChange), m_param(param)
{
	DEV_BROADCAST_DEVICEINTERFACE_W dev{};
	dev.dbcc_size = sizeof(dev);
	dev.dbcc_devicetype = DBT_DEVTYP_DEVICEINTERFACE;
	dev.dbcc_classguid = deviceGuid;
	m_hDevNotify = RegisterDeviceNotification(hWnd, &dev, DEVICE_NOTIFY_WINDOW_HANDLE);
	if (!m_hDevNotify)
		throw std::runtime_error("RegisterDeviceNotification error");
}
DeviceArrivalWatcher::~DeviceArrivalWatcher()
{
	KillTimer(m_hWnd, kDebounceTimerId);
	if (m_hDevNotify)
		UnregisterDeviceNotification(m_hDevNotify);
}

std::optional<LRESULT> DeviceArrivalWatcher::WndProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
    if (msg == WM_DEVICECHANGE) {
        if (wParam == DBT_DEVICEARRIVAL) {
            auto* hdr = reinterpret_cast<DEV_BROADCAST_HDR*>(lParam);
            if (hdr && hdr->dbch_devicetype == DBT_DEVTYP_DEVICEINTERFACE)
                SetTimer(m_hWnd, kDebounceTimerId, 400, nullptr);
            return 0;
        }
    }
    if (msg == WM_TIMER) {
        if (wParam == kDebounceTimerId) {
            KillTimer(m_hWnd, kDebounceTimerId);
            if (m_onChange)
                m_onChange(m_param);
            return 0;
        }
    }
    return std::nullopt;
}