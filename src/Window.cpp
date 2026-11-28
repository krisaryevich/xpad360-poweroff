#include "Window.hpp"

#include <format>

Window::Window(HINSTANCE hInstance)
{
	if (!hInstance)
		throw std::runtime_error("Invalid hInstance");
	m_hInstance = hInstance;

	WNDCLASSW windowClass { };
	windowClass.lpfnWndProc = &WndProcThunk;
	windowClass.hInstance = hInstance;
	windowClass.lpszClassName = APPLICATION_NAMEW;
	m_wndClassAtom = RegisterClassW(&windowClass);
	if (!m_wndClassAtom) {
		DWORD error = GetLastError();
		throw std::runtime_error(std::format("RegisterClassW failed: 0x{:X}", error));
	}

	m_hWnd = CreateWindowExW(
		0,
		APPLICATION_NAMEW,
		APPLICATION_NAMEW,
		WS_OVERLAPPED,
		0, 0, 0, 0,
		NULL,
		NULL,
		hInstance,
		this
	);
	if (!m_hWnd) {
		DWORD error = GetLastError();
		UnregisterClassW(MAKEINTATOM(m_wndClassAtom), m_hInstance);
		throw std::runtime_error(std::format("CreateWindowExW failed: 0x{:X}", error));
	}
}
Window::~Window()
{
	if (IsWindow(m_hWnd))
		DestroyWindow(m_hWnd);
	UnregisterClassW(MAKEINTATOM(m_wndClassAtom), m_hInstance);
}

HINSTANCE Window::GetInstance() const noexcept
{
	return m_hInstance;
}
HWND Window::GetHWND() const noexcept
{
	return m_hWnd;
}

void Window::RegisterWndProcHandler(std::weak_ptr<WindowProcBased> wndprocbased)
{
	m_wndProcHandlers.push_back(std::move(wndprocbased));
}

LRESULT CALLBACK Window::WndProcThunk(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
	Window* window = nullptr;

	if (msg == WM_NCCREATE) {
		CREATESTRUCTW* pCreate = reinterpret_cast<CREATESTRUCTW*>(lParam);
		window = reinterpret_cast<Window*>(pCreate->lpCreateParams);
		SetWindowLongPtrW(hWnd, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(window));
		return DefWindowProcW(hWnd, msg, wParam, lParam);
	}
	else if (msg == WM_DESTROY) {
		PostQuitMessage(0);
	}

	window = reinterpret_cast<Window*>(GetWindowLongPtrW(hWnd, GWLP_USERDATA));

	if (window) {
		for (auto& wndprocbased : window->m_wndProcHandlers) {
			if (auto lock = wndprocbased.lock()) {
				if (auto result = lock->WndProc(hWnd, msg, wParam, lParam))
					return *result;
			}
		}
	}

	return DefWindowProcW(hWnd, msg, wParam, lParam);
}

bool Window::PumpMessages()
{
	MSG msg{};
	if (GetMessageW(&msg, NULL, 0, 0) > 0) {
		TranslateMessage(&msg);
		DispatchMessageW(&msg);
		return true;
	}
	return false;
}