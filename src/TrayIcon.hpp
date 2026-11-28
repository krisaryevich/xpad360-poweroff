#pragma once

#include "Common.hpp"

#include "Window.hpp"

class TrayIcon : public WindowProcBased {
public:
	TrayIcon(HWND hWnd);
	~TrayIcon() override;
	TrayIcon(const TrayIcon&) = delete;
	TrayIcon& operator=(const TrayIcon&) = delete;

protected:
	std::optional<LRESULT> WndProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam) override;

	bool AddTrayIcon();
	void DestroyTrayIcon();
	void ShowContextMenu(HWND hWnd, POINT point);

	NOTIFYICONDATAW m_nid{};

	bool m_ownsIcon{false};

};