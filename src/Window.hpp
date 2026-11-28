#pragma once

#include "Common.hpp"

#include <vector>
#include <optional>

class Window;

class WindowProcBased {
public:
	virtual ~WindowProcBased() = default;

protected:
	// If an LRESULT message is returned, it is no longer passed to other handlers
	// Return std::nullopt if you don't need this behavior and DefWindowProc will be called after processing all handlers
	virtual std::optional<LRESULT> WndProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam) = 0;
	friend class Window;
};

class Window {
public:
	Window(HINSTANCE hInstance);
	~Window();
	Window(const Window&) = delete;
	Window& operator=(const Window&) = delete;
	Window(Window&&) = delete;
	Window& operator=(Window&&) = delete;

	HINSTANCE GetInstance() const noexcept;
	HWND GetHWND() const noexcept;

	void RegisterWndProcHandler(std::weak_ptr<WindowProcBased> wndprochandler);

	// GetMessage() loop
	// False if WM_QUIT was received or an error occurred
	bool PumpMessages();

protected:
	static LRESULT CALLBACK WndProcThunk(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam);

	HINSTANCE m_hInstance{};
	ATOM m_wndClassAtom{};
	HWND m_hWnd{};

	std::vector<std::weak_ptr<WindowProcBased>> m_wndProcHandlers{};
};