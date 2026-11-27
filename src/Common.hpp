#pragma once

#include <stdexcept>
#include <memory>
#include <string>

#include <windows.h>

#define APPLICATION_NAMEA "xpad360-poweroff"
#define APPLICATION_NAMEW L"xpad360-poweroff"
#if defined(UNICODE) || defined(_UNICODE)
#define APPLICATION_NAME APPLICATION_NAMEW
#else
#define APPLICATION_NAME APPLICATION_NAMEA
#endif

#define POLL_INTERVAL_MS 200
#define HOLD_INTERVAL_MS 1000
#define IDLE_POLL_INTERVAL_MS 1000

struct Config {
	UINT pollIntervalMs{ POLL_INTERVAL_MS };
	UINT holdIntervalMs{ HOLD_INTERVAL_MS };
	UINT idlePollIntervalMs{ IDLE_POLL_INTERVAL_MS };
};