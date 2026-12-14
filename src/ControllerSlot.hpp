#pragma once

#include <mutex>
#include <chrono>

#include "Common.hpp"
#include "XInputLoader.hpp"

class ControllerSlot {
public:
	ControllerSlot(DWORD index, HANDLE timerQueue, std::shared_ptr<XInputLoader> xil, Config cfg);
	~ControllerSlot();
	ControllerSlot(const ControllerSlot&) = delete;
	ControllerSlot& operator=(const ControllerSlot&) = delete;

	static VOID CALLBACK PollThunk(PVOID p, BOOLEAN);
	static VOID CALLBACK HoldThunk(PVOID p, BOOLEAN);

	void OnPoll();
	void OnHold();

	bool IsConnected();

protected:
	DWORD m_index{};

	bool m_connected{true};
	bool m_guideDown{};

	std::chrono::steady_clock::time_point m_pressedAt{};

	HANDLE m_timerQueue{};
	HANDLE m_pollTimer{};
	HANDLE m_holdTimer{};

	std::shared_ptr<XInputLoader> m_xil{};
	std::mutex m_mtx{};
	Config m_cfg{};
};