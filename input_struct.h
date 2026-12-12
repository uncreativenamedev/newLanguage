#pragma once
#include "defineUniversal.h"

#if TE_OPERATING_SYSTEM == TE_OPERATING_SYSTEM_WINDOWS
struct te_Input {
	uint8_t inner[TE_INPUT_LENGTH];
};
#elif TE_OPERATING_SYSTEM == TE_OPERATING_SYSTEM_LINUX
struct te_Input {

};
#endif