#pragma once
#include "defineUniversal.h"

#if TE_OPERATING_SYSTEM == TE_OPERATING_SYSTEM_WINDOWS

struct te_Path {
	uint16_t inner[256];
};
#elif TE_OPERATING_SYSTEM == TE_OPERATING_SYSTEM_LINUX

struct te_Path {
	uint8_t inner[256];
};
#endif