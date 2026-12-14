#pragma once
#include "ControllerSlot.hpp"

class ControllerManager {
public:
	ControllerManager(HANDLE timerQueue, std::shared_ptr<XInputLoader> xil, Config cfg);
	~ControllerManager();
	ControllerManager(const ControllerManager&) = delete;
	ControllerManager& operator=(const ControllerManager&) = delete;

	static VOID OnChangeThunk(LPVOID param);
protected:

	void OnChange();

	ControllerSlot m_controllers[4];

};