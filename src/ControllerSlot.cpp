#include "ControllerSlot.hpp"

ControllerSlot::ControllerSlot(DWORD index, HANDLE timerQueue, std::shared_ptr<XInputLoader> xil, Config cfg) : m_index(index), m_timerQueue(timerQueue), m_xil(std::move(xil)), m_cfg(cfg)
{
	if (!CreateTimerQueueTimer(&m_pollTimer, m_timerQueue, &PollThunk, this, 50, m_cfg.pollIntervalMs, WT_EXECUTEDEFAULT))
		throw std::runtime_error("CreateTimerQueueTimer failure");
}
ControllerSlot::~ControllerSlot()
{
	if (m_pollTimer) {
		while (!DeleteTimerQueueTimer(m_timerQueue, m_pollTimer, nullptr)) {
			DWORD result = GetLastError();
			if (result == ERROR_IO_PENDING) break;
		};
	}
	if (m_holdTimer) {
		while (!DeleteTimerQueueTimer(m_timerQueue, m_holdTimer, nullptr)) {
			DWORD result = GetLastError();
			if (result == ERROR_IO_PENDING) break;
		};
	}
}

VOID CALLBACK ControllerSlot::PollThunk(PVOID p, BOOLEAN)
{
	static_cast<ControllerSlot*>(p)->OnPoll();
}
VOID CALLBACK ControllerSlot::HoldThunk(PVOID p, BOOLEAN)
{
	static_cast<ControllerSlot*>(p)->OnHold();
}

void ControllerSlot::OnPoll()
{
	XINPUT_STATE state { };

	std::lock_guard lock(m_mtx);

	const bool connected = m_xil->XInputGetStateEx(m_index, &state) == ERROR_SUCCESS;
	const bool guide = state.Gamepad.wButtons & XINPUT_GAMEPAD_GUIDE;

	if (connected != m_connected) {
		m_connected = connected;
		if (connected)
			CreateTimerQueueTimer(&m_pollTimer, m_timerQueue, &PollThunk, this, m_cfg.pollIntervalMs, m_cfg.pollIntervalMs, WT_EXECUTEDEFAULT);
		else {
			while (!DeleteTimerQueueTimer(m_timerQueue, m_pollTimer, nullptr)) {
				DWORD result = GetLastError();
				if (result == ERROR_IO_PENDING) break;
			};
			m_pollTimer = nullptr;
		}
	}

	if (guide && !m_guideDown) {
		m_guideDown = true;
		m_pressedAt = std::chrono::steady_clock::now();
		CreateTimerQueueTimer(&m_holdTimer, m_timerQueue, &HoldThunk, this, m_cfg.holdIntervalMs, 0, WT_EXECUTEDEFAULT);
	}
	else if (!guide && m_guideDown) {
		m_guideDown = false;
		if (m_holdTimer) {
			while (!DeleteTimerQueueTimer(m_timerQueue, m_holdTimer, nullptr)) {
				DWORD result = GetLastError();
				if (result == ERROR_IO_PENDING) break;
			};
			m_holdTimer = nullptr;
		}
	}
}
void ControllerSlot::OnHold()
{
	std::lock_guard lock(m_mtx);

	if (!m_guideDown)
		return;

	m_xil->XInputPowerOffController(m_index);
}

bool ControllerSlot::IsConnected()
{
	return m_connected;
}