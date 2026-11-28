#include "TrayIcon.hpp"
#include <windowsx.h>

namespace {
	constexpr UINT     kTrayCallback = WM_APP + 1;
	constexpr UINT_PTR kExitCommand = 1001;
	constexpr int kControllerIcon = 40;
	const UINT wmTaskbarCreated = RegisterWindowMessageW(L"TaskbarCreated");

	HICON LoadControllerIcon()
	{
		// Load from setupapi.dll controller icon
		HMODULE library = LoadLibraryExW(L"setupapi.dll", nullptr, LOAD_LIBRARY_AS_IMAGE_RESOURCE | LOAD_LIBRARY_SEARCH_SYSTEM32);
		if (library == nullptr)
			return NULL;

		HICON icon = static_cast<HICON>(LoadImageW(
			library,
			MAKEINTRESOURCEW(kControllerIcon),
			IMAGE_ICON,
			GetSystemMetrics(SM_CXSMICON),
			GetSystemMetrics(SM_CYSMICON),
			LR_DEFAULTCOLOR
		));

		FreeLibrary(library);

		return icon;
	}
}

TrayIcon::TrayIcon(HWND hWnd)
{
	if (!hWnd)
		throw std::runtime_error("Invalid HWND");

	m_nid.cbSize = sizeof(NOTIFYICONDATAW);
	m_nid.hWnd = hWnd;
	m_nid.uID = 1;
	m_nid.uFlags = NIF_TIP | NIF_ICON | NIF_MESSAGE | NIF_SHOWTIP;
	m_nid.uCallbackMessage = kTrayCallback;
	m_nid.uVersion = NOTIFYICON_VERSION_4;
	wcscpy_s(m_nid.szTip, APPLICATION_NAMEW);
	
	m_nid.hIcon = LoadControllerIcon();
	m_ownsIcon = (m_nid.hIcon != nullptr);
	if (!m_nid.hIcon)
		m_nid.hIcon = LoadIconW(nullptr, IDI_APPLICATION);

	if (!AddTrayIcon()) {
		DestroyIcon(m_nid.hIcon);
		throw std::runtime_error("Adding the tray icon failed");
	}
}

TrayIcon::~TrayIcon()
{
	DestroyTrayIcon();
	if (m_ownsIcon)
		DestroyIcon(m_nid.hIcon);
}

bool TrayIcon::AddTrayIcon()
{
	if (!Shell_NotifyIconW(NIM_ADD, &m_nid))
		return false;

	if (!Shell_NotifyIconW(NIM_SETVERSION, &m_nid)) {
		Shell_NotifyIconW(NIM_DELETE, &m_nid);
		return false;
	}
	return true;
}
void TrayIcon::DestroyTrayIcon()
{
	Shell_NotifyIconW(NIM_DELETE, &m_nid);
}

void TrayIcon::ShowContextMenu(HWND hWnd, POINT point)
{
	HMENU hMenu = CreatePopupMenu();
	if (!hMenu) return;

	AppendMenuW(hMenu, MF_STRING | MF_DISABLED | MF_GRAYED, 0, APPLICATION_NAMEW);
	AppendMenuW(hMenu, MF_SEPARATOR, 0, 0);
	AppendMenuW(hMenu, MF_STRING, kExitCommand, L"Exit");

	SetForegroundWindow(hWnd);

	TrackPopupMenu(
		hMenu,
		TPM_RIGHTBUTTON | TPM_BOTTOMALIGN | TPM_LEFTALIGN,
		point.x,
		point.y,
		0,
		hWnd,
		NULL
	);

	PostMessageW(hWnd, WM_NULL, 0, 0);
	DestroyMenu(hMenu);
}

std::optional<LRESULT> TrayIcon::WndProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
	// When Explorer restarts, the shell broadcasts to all top-level windows whenever the taskbar is created
	if (msg == wmTaskbarCreated) {
		AddTrayIcon();
		return 0;
	}

	switch (msg) {
	case kTrayCallback:
		switch (LOWORD(lParam)) {
			case NIN_SELECT:
			case NIN_KEYSELECT:
			case WM_CONTEXTMENU:
				ShowContextMenu(hWnd, POINT{ GET_X_LPARAM(wParam), GET_Y_LPARAM(wParam) });
				break;
		}
		return 0;
	case WM_COMMAND:
		if (HIWORD(wParam) != 0)
			break;
		switch (LOWORD(wParam)) {
		case kExitCommand:
			DestroyWindow(hWnd);
			return 0;
		}
		break;
	}

	return std::nullopt;
}