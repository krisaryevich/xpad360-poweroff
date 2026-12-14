#include "ControllerManager.hpp"

ControllerManager::ControllerManager(HANDLE timerQueue, std::shared_ptr<XInputLoader> xil, Config cfg)
	: m_controllers{ ControllerSlot(0, timerQueue, xil, cfg),
					 ControllerSlot(1, timerQueue, xil, cfg),
					 ControllerSlot(2, timerQueue, xil, cfg),
					 ControllerSlot(3, timerQueue, xil, cfg) }
{
	
}
ControllerManager::~ControllerManager()
{

}

VOID ControllerManager::OnChangeThunk(LPVOID param)
{
	static_cast<ControllerManager*>(param)->OnChange();
}

void ControllerManager::OnChange()
{
	for (auto& controller : m_controllers) {
		if (!controller.IsConnected())
			controller.OnPoll();
	}
}
