#pragma once

#include <memory>
#include <mutex>
#include <chrono>

#include "XInputLoader.hpp"
#include "Config.hpp"

class ControllerSlot {
public:
	ControllerSlot(DWORD index, HANDLE timerQueue, std::shared_ptr<XInputLoader> xil, Config cfg);
	~ControllerSlot();

	static VOID CALLBACK PollThunk(PVOID p, BOOLEAN);
	static VOID CALLBACK HoldThunk(PVOID p, BOOLEAN);

	void OnPoll();
	void OnHold();

protected:
	DWORD m_index{};

	bool m_connected{};
	bool m_guideDown{};

	std::chrono::steady_clock::time_point m_pressedAt{};

	HANDLE m_timerQueue{};
	HANDLE m_pollTimer{};
	HANDLE m_holdTimer{};

	std::shared_ptr<XInputLoader> m_xil{};
	std::mutex m_mtx{};
	Config m_cfg{};
};